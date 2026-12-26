#include "md2manc.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MAX_CODE_BLOCK_LINE_LENGTH 1024

static char line[MAX_CODE_BLOCK_LINE_LENGTH];
static unsigned int line_length = 0;

static void append_to_line(const char *text, unsigned int size)
{
    if (line_length + size > MAX_CODE_BLOCK_LINE_LENGTH) {
        error("line in code block is too long (≥1 KiB)");
        exit(1);
    }

    memcpy(line + line_length, text, size);
    line_length += size;
}

static void clear_line(void)
{
    line_length = 0;
}

int handle_text(const char *text, unsigned int size)
{
    if (block->type == heading && block->level == 1)
        in_synopsis_section = strncasecmp(text, "SYNOPSIS", size) == 0;

    put_text(text, size);
    return 0;
}

int handle_nullchar(void)
{
    print_text("\\[uFFFD]");
    return 0;
}

int handle_hard_break(void)
{
    push_paragraph();
    return 0;
}

int handle_soft_break(void)
{
    print_text(" ");
    return 0;
}

int handle_entity(const char *text, unsigned int size)
{
    char entity[48];

    if (size > sizeof(entity) - 1)
        return handle_nullchar();

    memcpy(entity, text, size);
    entity[size] = '\0';

    if (strncmp(entity, "&#x", 3) == 0)
        print_text("\\[u%04lX]", strtoul(entity + 3, NULL, 16));
    else if (strncmp(entity, "&#", 2) == 0)
        print_text("\\[u%04lX]", strtoul(entity + 2, NULL, 10));
    else if (parse_named_entity(entity) != 0)
        warning("invalid HTML named entity: %s", entity);

    return 0;
}

int handle_code(const char *text, unsigned int size)
{
    if (block->type != code_block) {
        put_text(text, size);
        return 0;
    }

    append_to_line(text, size);

    if (text[size - 1] != '\n')
        return 0;

    line[--line_length] = '\0';

    switch (block->highlighting) {
    case no_highlighting:
        if (line_length == 0) {
            push_paragraph();
            break;
        }

        put_text(line, line_length);
        break_line();
        break;
    case c_highlighting:
        highlight_c(line);
        break;
    case usage_highlighting:
        highlight_usage(line);
        break;
    default:
        assert(!"invalid highlighting type");
        abort();
    }

    clear_line();
    return 0;
}
