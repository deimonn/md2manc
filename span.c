#include "md2manc.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SPAN_NESTING 32

int suppress_span = 0;

// *INDENT-OFF*
static char font_stack[MAX_SPAN_NESTING] = {'P'};
static char *font = font_stack;
// *INDENT-ON*

//==========//
// Emphasis //
//==========//

int enter_emphasis(void)
{
    *++font = 'I';
    set_font('I');
    return 0;
}

int leave_emphasis(void)
{
    set_font(*--font);
    return 0;
}

//========//
// Strong //
//========//

int enter_strong(void)
{
    *++font = 'B';
    set_font('B');
    return 0;
}

int leave_strong(void)
{
    set_font(*--font);
    return 0;
}

//======//
// Link //
//======//

enum link_type {
    relative_link,
    absolute_link,
    mail_address,
};

static enum link_type link_type;
static bool is_autolink;

int enter_link(MD_SPAN_A_DETAIL *detail)
{
    MD_ATTRIBUTE href = detail->href;

    if (!memchr(href.text, ':', href.size)) {
        link_type = relative_link;
        return 0;
    }

    if (block->type == heading) {
        warning("ignoring non-relative link in heading");
        return 0;
    }

    if (href.size >= 7 && memcmp(href.text, "mailto:", 7) == 0) {
        link_type = mail_address;
        put_MT(href.text + 7, href.size - 7);
    } else {
        link_type = absolute_link;
        put_UR(href.text, href.size);
    }

    is_autolink = detail->is_autolink;

    if (is_autolink)
        suppress_span++;

    return 0;
}

int leave_link(void)
{
    if (link_type == relative_link || block->type == heading)
        return 0;

    if (link_type == mail_address)
        put_ME();
    else
        put_UE();

    if (is_autolink)
        suppress_span--;

    return 0;
}

//=======//
// Image //
//=======//

int enter_image(void)
{
    warning("ignoring image element");
    suppress_span++;
    return 0;
}

int leave_image(void)
{
    suppress_span--;
    return 0;
}
