#ifndef _MD2MANC_H
#define _MD2MANC_H

#include <stdbool.h>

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

/* Identifies block mode. */
enum block_mode {
    default_block,
    indented_block,
    ordered_list_block,
    unordered_list_block,
    definition_list_block,
    c_code_block,
    usage_code_block
};

/* Pointer to the mode of the current block. */
extern enum block_mode *block_mode;
/* Tracks whether we're currently in a heading block and which level it is. */
extern int in_heading_block;
/* Whether the current block is below a SYNOPSIS heading. */
extern bool in_synopsis_section;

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

/* Generate a warning but otherwise continue with conversion. Returns 0. */
int warning(const char *format, ...) md2manc_printf(1, 2);

/* Generate an error and stop execution. */
void error(const char *format, ...) md2manc_printf(1, 2);

//============//
// entities.c //
//============//

/* Parses an HTML named entity like &LT; and prints equivalent roff. */
int parse_named_entity(const char *entity);

//========//
// span.c //
//========//

/* Identifies text mode. */
enum text_mode {
    default_text,
    italic_text,
    bold_text,
    suppress_text
};

/* Pointer to the current text mode. */
extern enum text_mode *text_mode;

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

/* Print normal text. */
int print_text(const char *text, unsigned int size);

/* Print null character. */
int print_nullchar(void);

/* Print hard break. */
int print_hard_break(void);

/* Print soft break. */
int print_soft_break(void);

/* Parse and print HTML entity. */
int print_entity(const char *text, unsigned int size);

/* Process and print code. */
int print_code(const char *text, unsigned int size);

#endif
