#include "md2manc.h"

#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MAX_HIGHLIGHT_LINE_LENGTH 1024

//==============//
// Highlighting //
//==============//

static char line[MAX_HIGHLIGHT_LINE_LENGTH];
static unsigned int line_length = 0;

static void append_to_line(const char *text, unsigned int size)
{
    if (line_length + size > MAX_HIGHLIGHT_LINE_LENGTH) {
        error("line in syntax highlighted code is too long (≥1 KiB)");
        exit(1);
    }

    memcpy(line + line_length, text, size);
    line_length += size;
}

static void clear_line(void)
{
    line_length = 0;
}

static bool is_identifier_starter(int c)
{
    return isalpha(c) || c == '_' || c == '#';
}

static bool is_identifier(int c)
{
    return isalnum(c) || c == '_';
}

static int handle_c_code(const char *text, unsigned int size)
{
    append_to_line(text, size);

    if (text[size - 1] != '\n')
        return 0;

    if (*line == '.')
        print_text("\\&");

    bool in_token = false;
    bool is_variable = line_length >= 7 && memcmp(line, "extern ", 7) == 0;
    bool is_typedef = line_length >= 8 && memcmp(line, "typedef ", 8) == 0;
    bool follows_def_kw = false;

    for (unsigned int i = 0; i < line_length; i++) {
        int cc = line[i];

        if (!in_token && is_identifier_starter(cc)) {
            if (follows_def_kw) {
                follows_def_kw = false;
                in_token = true;
                set_font('B');
                print_text("%c", cc);
                continue;
            }

            unsigned int wb = i + 1;

            while (wb < line_length) {
                if (!is_identifier(line[wb]) && !strchr("[]", line[wb]))
                    break;

                wb++;
            }

            unsigned int len = wb - i;

            if (len == 4 && memcmp(line + i, "void", len) == 0) {
                print_text("void");
                i += len - 1;
                continue;
            }

            if (len == 5 && memcmp(line + i, "union", len) == 0) {
                print_text("union");
                follows_def_kw = true;
                i += len - 1;
                continue;
            }

            if (len == 6 && memcmp(line + i, "struct", len) == 0) {
                print_text("struct");
                follows_def_kw = true;
                i += len - 1;
                continue;
            }

            if (len == 7 && memcmp(line + i, "#define", len) == 0) {
                print_text("#define");
                follows_def_kw = true;
                i += len - 1;
                continue;
            }

            if (wb < line_length) {
                if (strchr("(", line[wb])) {
                    in_token = true;
                    set_font('B');
                } else if (strchr(",)", line[wb])) {
                    in_token = true;
                    set_font('I');
                } else if (line[wb] == ';') {
                    if (is_variable || is_typedef) {
                        in_token = true;
                        set_font('B');
                    } else {
                        in_token = true;
                        set_font('I');
                    }
                }
            }

            print_text("%c", cc);
            continue;
        }

        if (!isspace(cc))
            follows_def_kw = false;

        if (in_token && (isspace(cc) || strchr(",;()[]{}", cc))) {
            in_token = false;
            set_font('P');
            print_text("%c", cc);
            continue;
        }

        if (cc == '-') {
            print_text("\\-");
            continue;
        }

        if (cc == '\\') {
            print_text("\\e");
            continue;
        }

        print_text("%c", cc);
    }

    clear_line();
    return 0;
}

static bool is_usage_separator(int c)
{
    return isspace(c) || strchr("[]|.", c);
}

static int handle_usage_code(const char *text, unsigned int size)
{
    append_to_line(text, size);

    if (text[size - 1] != '\n')
        return 0;

    bool in_token = false;

    if (!isspace(*line)) {
        set_font('B');
        in_token = true;
    }

    int pc;
    int cc = '\n';

    for (unsigned int i = 0; i < line_length - 1; i++) {
        pc = cc;
        cc = line[i];

        if (i && in_token && is_usage_separator(cc)) {
            in_token = false;
            set_font('P');
        }

        if (cc == '-') {
            if (!in_token && is_usage_separator(pc)) {
                in_token = true;
                set_font('B');
            }

            print_text("\\-");
            continue;
        }

        if (isalpha(cc)) {
            if (!in_token && is_usage_separator(pc)) {
                in_token = true;
                set_font('I');
            }

            print_text("%c", cc);
            continue;
        }

        if (cc == '\\') {
            print_text("\\e");
            continue;
        }

        print_text("%c", cc);
    }

    break_line();
    clear_line();
    return 0;
}

//======//
// Text //
//======//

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
    if (block->type == c_synopsis)
        return handle_c_code(text, size);
    if (block->type == usage_synopsis)
        return handle_usage_code(text, size);

    put_text(text, size);
    return 0;
}
