#ifndef _MD2MANC_H
#define _MD2MANC_H

#include <stdbool.h>
#include <stdio.h>

#include <md4c.h>

#ifdef __has_attribute
#if __has_attribute(__format__)
#define md2manc_printf(FORMAT_IDX, FIRST_ARG) \
    __attribute__((__format__(__printf__, FORMAT_IDX, FIRST_ARG)))
#endif
#if __has_attribute(__noreturn__)
#define md2manc_noreturn __attribute__((__noreturn__))
#endif
#endif

#ifndef md2manc_printf
#define md2manc_printf(FORMAT_IDX, FIRST_ARG)
#endif

#ifndef md2manc_noreturn
#define md2manc_noreturn
#endif

//=========//
// block.c //
//=========//

/* Identifies block types. */
enum block_type {
    paragraph,
    heading,
    block_quote,
    ordered_list,
    unordered_list,
    definition_list,
    list_item,
    code_block
};

/* Determines what kind of highlighting should be performed for a code_block. */
enum highlighting_type {
    no_highlighting,
    c_highlighting,
    usage_highlighting
};

/* Block context. */
struct block {
    /* Type of the block. */
    enum block_type type;
    /* Type of highlighting to perform for the code_block. */
    enum highlighting_type highlighting;
    /* Skip this number of following paragraph instructions. */
    int paragraph_traps;
    /* Next ordered list cardinal. */
    int cardinal;
    /* Heading level. */
    signed char level;
    /* Whether the list is tight. */
    bool tight;
    /* Inset amount. */
    const char *inset;
};

/* Pointer to the current block's context. */
extern struct block *block;
/* Whether the current block is below a SYNOPSIS heading. */
extern bool in_synopsis_section;

/* Push a paragraph instruction corresponding to the current block context. */
void push_paragraph(void);

/* Block quote. */
int enter_block_quote(void);
int leave_block_quote(void);

/* Unordered list. */
int enter_unordered_list(MD_BLOCK_UL_DETAIL *detail);
int leave_unordered_list(void);

/* Ordered list. */
int enter_ordered_list(MD_BLOCK_OL_DETAIL *detail);
int leave_ordered_list(void);

/* List item. */
int enter_list_item(void);
int leave_list_item(void);

/* Heading. */
int enter_heading(MD_BLOCK_H_DETAIL *detail);
int leave_heading(void);

/* Code block. */
int enter_code_block(MD_BLOCK_CODE_DETAIL *detail);
int leave_code_block(void);

/* Paragraph. */
int enter_paragraph(void);
int leave_paragraph(void);

/* Table. */
int enter_paragraph(void);
int leave_paragraph(void);

//==============//
// diagnostic.c //
//==============//

/* Generate a warning. Returns 0. */
int warning(const char *format, ...) md2manc_printf(1, 2);

/* Generate an error. */
void error(const char *format, ...) md2manc_printf(1, 2);

//============//
// entities.c //
//============//

/* Parses an HTML named entity like &LT; and prints equivalent roff. */
int parse_named_entity(const char *entity);

//===============//
// highlight_c.c //
//===============//

/* Parses and generates highlighted output for a given C synopsis line. The line
 * should be null-terminated and stripped of its line ending. */
void highlight_c(const char *line);

//===================//
// highlight_usage.c //
//===================//

/* Parses and generates highlighted output for a given usage synopsis line. The
 * line should be null-terminated and stripped of its line ending. */
void highlight_usage(const char *line);

//========//
// roff.c //
//========//

/* Sets the stream to write roff output to. */
void set_output(FILE *file);

/* Resets the font back to 'P' and starts a new line if not already at the start
 * of one. */
void break_line(void);

/* Set font face; one of 'B', 'I' or 'P'. 'P' is the default; 'B' and 'I' can
 * only be set if the current font is 'P', otherwise the font must be reset to
 * 'P' first. If the cursor is currently within an instruction, invokes
 * break_line(). */
void set_font(char value);

/* Writes regular text to the output. If the cursor is currently within an
 * instruction, invokes break_line(). */
void put_text(const char *text, unsigned int length);

/* Writes raw unescaped text to the output. If the cursor is currently within an
 * instruction, invokes break_line(). */
void print_text(const char *format, ...) md2manc_printf(1, 2);

/* Starts a new instruction in the output. */
void put_instr(const char *instr);

/* Writes a parameter to an instruction in the output. Cursor must be currently
 * within an instruction line. */
void put_param(const char *param, unsigned int length);

/* Writes a raw parameter to an instruction in the output. Cursor must be
 * currently within an instruction line. Parameter text will not be escaped
 * and should not contain any new lines. */
void print_param(const char *format, ...) md2manc_printf(1, 2);

/* Breaks and writes a comment to a new line in the output. Comment should not
 * contain any new lines. */
void print_comment(const char *format, ...) md2manc_printf(1, 2);

/* Puts a .TH instruction with the provided parameters. identifier and section
 * are required; the rest are optional. */
void put_TH(const char *identifier, const char *section,
            const char *middle_footer, const char *footer_inside,
            const char *header_middle);

/* Puts a .SH instruction, optionally with the given heading_text. */
void put_SH(const char *heading_text);

/* Puts a .SS instruction, optionally with the given subheading_text. */
void put_SS(const char *subheading_text);

/* Puts a .RS instruction, optionally with the given inset_amount. Note that
 * inset_amount will be passed raw (not escaped). */
void put_RS(const char *inset_amount);

/* Puts a .RE instruction, optionally with the given inset_level. Note that
 * inset_level will be passed raw (not escaped). */
void put_RE(const char *inset_level);

/* Puts a .PP instruction. */
void put_PP(void);

/* Puts a .TP instruction, optionally with the given indentation. Note that
 * indentation will be passed raw (not escaped). */
void put_TP(const char *indentation);

/* Puts a .IP instruction with the provided parameters. Note bullet and space
 * are both optional and will be passed raw (not escaped). */
void put_IP(const char *bullet, const char *space);

/* Puts a .MT instruction with the given address. */
void put_MT(const char *address, unsigned int length);

/* Puts a .ME instruction. Text immediately following it will be considered
 * trailing text, thus it does not need passing as a parameter. */
void put_ME(void);

/* Puts a .UR instruction with the given address. */
void put_UR(const char *uri, unsigned int length);

/* Puts a .UE instruction. Text immediately following it will be considered
 * trailing text, thus it does not need passing as a parameter. */
void put_UE(void);

//========//
// span.c //
//========//

/* If non-zero, anything that isn't a new instruction should be suppressed for
 * the current span. */
extern int suppress_span;

/* Emphasis. */
int enter_emphasis(void);
int leave_emphasis(void);

/* Strong. */
int enter_strong(void);
int leave_strong(void);

/* Link. */
int enter_link(MD_SPAN_A_DETAIL *detail);
int leave_link(void);

/* Image. */
int enter_image(void);
int leave_image(void);

//========//
// text.c //
//========//

/* Handle normal text. */
int handle_text(const char *text, unsigned int size);

/* Handle null character. */
int handle_nullchar(void);

/* Handle hard break. */
int handle_hard_break(void);

/* Handle soft break. */
int handle_soft_break(void);

/* Parse and handle HTML entity. */
int handle_entity(const char *text, unsigned int size);

/* Process and handle code text. */
int handle_code(const char *text, unsigned int size);

#endif
