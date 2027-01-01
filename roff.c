#include "md2manc.h"

#include <assert.h>
#include <stdarg.h>
#include <string.h>

static char font = 'P';
static bool start_of_line = true;
static bool instruction = false;

FILE *out;

void set_output(FILE *file)
{
    out = file;
}

void break_line(void)
{
    if (start_of_line)
        return;

    if (font != 'P') {
        font = 'P';
        fprintf(out, "\\fP");
    }

    fputc('\n', out);

    start_of_line = true;
    instruction = false;
}

void set_font(char value)
{
    assert("value must be 'P', 'B' or 'I'" &&
           (value == 'P' || value == 'B' || value == 'I'));

    if (instruction)
        break_line();
    if (font == value)
        return;
    if (font != 'P' && value != 'P')
        fprintf(out, "\\fP");

    font = value;

    fprintf(out, "\\f%c", value);
    start_of_line = false;
}

static void escape_text(const char *text, unsigned int length)
{
    for (unsigned int i = 0; i < length; i++) {
        assert("use break_line() to insert new lines" && text[i] != '\n');

        switch (text[i]) {
        case '-':
            fprintf(out, "\\-");
            continue;
        case '"':
            fprintf(out, "\\(dq");
            continue;
        case '\\':
            fprintf(out, "\\e");
            continue;
        default:
            fputc(text[i], out);
            continue;
        }
    }
}

void put_text(const char *text, unsigned int length)
{
    if (length == 0)
        return;
    if (instruction)
        break_line();
    if (start_of_line && text[0] == '.')
        fprintf(out, "\\&");

    start_of_line = false;
    escape_text(text, length);
}

void print_text(const char *format, ...)
{
    if (instruction)
        break_line();

    va_list args;
    va_start(args, format);

    start_of_line = false;
    vfprintf(out, format, args);

    va_end(args);
}

void put_instr(const char *instr)
{
    break_line();

    start_of_line = false;
    fprintf(out, ".%s", instr);

    instruction = true;
}

void put_param(const char *param, unsigned int length)
{
    assert("can only put params in an instruction line" && instruction);

    bool needs_quoting = length == 0 || memchr(param, ' ', length);

    fputc(' ', out);

    if (needs_quoting)
        fputc('"', out);

    escape_text(param, length);

    if (needs_quoting)
        fputc('"', out);
}

void print_param(const char *format, ...)
{
    assert("can only put params in an instruction line" && instruction);
    assert("format string must not contain new lines" && !strchr(format, '\n'));

    va_list args;
    va_start(args, format);

    fputc(' ', out);
    vfprintf(out, format, args);

    va_end(args);
}

void print_comment(const char *format, ...)
{
    assert("format string must not contain new lines" && !strchr(format, '\n'));

    va_list args;
    va_start(args, format);

    break_line();

    fprintf(out, ".\\\" ");
    vfprintf(out, format, args);
    fputc('\n', out);

    va_end(args);
}

void put_TH(const char *identifier, const char *section,
            const char *middle_footer, const char *footer_inside,
            const char *header_middle)
{
    assert("identifier must not be NULL" && identifier);
    assert("section must not be NULL" && section);

    put_instr("TH");

    put_param(identifier, strlen(identifier));
    put_param(section, strlen(section));

    if (!middle_footer)
        return;

    put_param(middle_footer, strlen(middle_footer));

    if (!footer_inside)
        return;

    put_param(footer_inside, strlen(footer_inside));

    if (!header_middle)
        return;

    put_param(header_middle, strlen(header_middle));
}

void put_SH(const char *heading_text)
{
    put_instr("SH");

    if (heading_text)
        put_param(heading_text, strlen(heading_text));
}

void put_SS(const char *subheading_text)
{
    put_instr("SS");

    if (subheading_text)
        put_param(subheading_text, strlen(subheading_text));
}

void put_RS(const char *inset_amount)
{
    put_instr("RS");

    if (inset_amount)
        print_param("%s", inset_amount);
}

void put_RE(const char *inset_level)
{
    put_instr("RE");

    if (inset_level)
        print_param("%s", inset_level);
}

void put_PP(void)
{
    put_instr("PP");
}

void put_TP(const char *indentation)
{
    put_instr("TP");

    if (indentation)
        print_param("%s", indentation);
}

void put_IP(const char *mark, const char *indentation)
{
    put_instr("IP");

    if (!mark)
        return;

    print_param("%s", mark);

    if (!indentation)
        return;

    print_param("%s", indentation);
}

void put_MT(const char *address, unsigned int length)
{
    assert("address must not be NULL" && address);

    put_instr("MT");
    put_param(address, length);
}

void put_ME(void)
{
    break_line();
    print_text(".ME \\&");
}

void put_UR(const char *uri, unsigned int length)
{
    assert("uri must not be NULL" && uri);

    put_instr("UR");
    put_param(uri, length);
}

void put_UE(void)
{
    break_line();
    print_text(".UE \\&");
}

void put_nf(void)
{
    put_instr("nf");
}

void put_fi(void)
{
    put_instr("fi");
}
