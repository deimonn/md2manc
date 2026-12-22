#include "md2manc.h"

#include <md4c.h>

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>

#define MAX_BLOCK_NESTING 32

static struct block block_stack[MAX_BLOCK_NESTING];
struct block *block = block_stack;

bool in_synopsis_section = false;

static void push_block(struct block new_block)
{
    if (block - block_stack > MAX_BLOCK_NESTING) {
        error("too many nested blocks");
        exit(1);
    }

    if (block->inset)
        put_RS(NULL);

    block->paragraph_traps = 0;
    *++block = new_block;
}

static void pop_block(void)
{
    block--;

    if (block->inset)
        put_RE(NULL);
}

void push_paragraph(void)
{
    if (block->paragraph_traps) {
        block->paragraph_traps--;
        return;
    }

    if (block->inset)
        put_IP("\\&", block->inset);
    else
        put_PP();
}

//=============//
// Block quote //
//=============//

int enter_block_quote(void)
{
    struct block new_block = {
        .type = block_quote,
        .inset = "7n"
    };

    push_block(new_block);
    return 0;
}

int leave_block_quote(void)
{
    pop_block();
    return 0;
}

//================//
// Unordered list //
//================//

int enter_unordered_list(MD_BLOCK_UL_DETAIL *detail)
{
    if (detail->mark == '+' && !detail->is_tight) {
        struct block new_block = {
            .type = definition_list
        };

        push_block(new_block);
        return 0;
    }

    struct block new_block = {
        .type = unordered_list,
        .tight = detail->is_tight
    };

    push_block(new_block);
    return 0;
}

int leave_unordered_list(void)
{
    pop_block();
    return 0;
}

//==============//
// Ordered list //
//==============//

int enter_ordered_list(MD_BLOCK_OL_DETAIL *detail)
{
    struct block new_block = {
        .type = ordered_list,
        .cardinal = detail->start,
        .tight = detail->is_tight
    };

    push_block(new_block);
    return 0;
}

int leave_ordered_list(void)
{
    pop_block();
    return 0;
}

//===========//
// List item //
//===========//

int enter_list_item(void)
{
    assert("list item should only occur within a list" &&
           (block->type == ordered_list || block->type == unordered_list ||
            block->type == definition_list));

    struct block new_block = {
        .type = list_item
    };

    char cardinal[32];

    switch (block->type) {
    case unordered_list:
        new_block.paragraph_traps = 1;
        new_block.inset = "2n";

        push_block(new_block);
        put_IP("\\(bu", "2n");
        return 0;
    case ordered_list:
        sprintf(cardinal, "(%i)", block->cardinal++);

        new_block.paragraph_traps = 1;
        new_block.inset = "7n";

        push_block(new_block);
        put_IP(cardinal, "7n");
        return 0;
    case definition_list:
        new_block.paragraph_traps = 2;
        new_block.inset = "7n";

        push_block(new_block);
        put_TP("7n");
        return 0;
    default:
        assert(!"invalid list item block type");
        abort();
    }
}

int leave_list_item(void)
{
    if (block[-1].type == definition_list && block->paragraph_traps) {
        warning("missing tag and/or definition in definition list");

        for (; block->paragraph_traps; block->paragraph_traps--) {
            print_text("\\&");
            break_line();
        }
    }

    pop_block();
    return 0;
}

//=========//
// Heading //
//=========//

int enter_heading(MD_BLOCK_H_DETAIL *detail)
{
    struct block new_block = {
        .type = heading,
        .level = detail->level
    };

    push_block(new_block);

    if (detail->level == 1) {
        put_SH(NULL);
    } else if (detail->level == 2) {
        put_SS(NULL);
    } else {
        put_PP();
        set_font('B');
        warning("heading level %i unsupported", detail->level);
    }

    return 0;
}

int leave_heading(void)
{
    if (block->level <= 2)
        block[-1].paragraph_traps = 1;

    pop_block();
    break_line();

    return 0;
}

//============//
// Code block //
//============//

int enter_code_block(MD_BLOCK_CODE_DETAIL *detail)
{
    struct block new_block = {
        .type = code_block
    };

    if (in_synopsis_section) {
        MD_ATTRIBUTE lang = detail->lang;

        if (lang.size) {
            if (strncasecmp("C", lang.text, lang.size) == 0)
                new_block.type = c_synopsis;
            else if (strncasecmp("Usage", lang.text, lang.size) == 0)
                new_block.type = usage_synopsis;
        }

        push_block(new_block);
    } else {
        new_block.inset = "7n";
        push_block(new_block);
        put_IP("\\&", "7n");
    }

    put_instr("nf");
    return 0;
}

int leave_code_block(void)
{
    put_instr("fi");
    pop_block();
    return 0;
}

//===========//
// Paragraph //
//===========//

int enter_paragraph(void)
{
    push_paragraph();
    return 0;
}

int leave_paragraph(void)
{
    break_line();
    return 0;
}
