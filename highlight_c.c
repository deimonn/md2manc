#include "md2manc.h"

#include <ctype.h>
#include <string.h>

#define MAX_TOKENIZED_LENGTH 512

enum token_kind {
    eol,
    whitespace,
    word,
    symbols
};

enum token_style {
    plain,
    bold,
    italic
};

struct token {
    enum token_kind kind;
    enum token_style style;
    const char *text;
    int length;
};

static bool token_eq(const struct token *token, const char *text)
{
    int length = strlen(text);

    return token->length == length && memcmp(token->text, text, length) == 0;
}

static int match_whitespace(const char *cursor)
{
    const char *start = cursor;

    while (isspace(*cursor))
        cursor++;

    return cursor - start;
}

static int match_word(const char *cursor)
{
    const char *start = cursor;

    while (isalnum(*cursor) || *cursor == '_')
        cursor++;

    return cursor - start;
}

static int match_symbols(const char *cursor)
{
    const char *start = cursor;

    while (*cursor && !isspace(*cursor) && !isalnum(*cursor) && *cursor != '_')
        cursor++;

    return cursor - start;
}

static struct token get_token(const char **cursor)
{
    struct token token = {
        .text = *cursor
    };

    if (token.length = match_whitespace(*cursor))
        token.kind = whitespace;
    else if (token.length = match_word(*cursor))
        token.kind = word;
    else if (token.length = match_symbols(*cursor))
        token.kind = symbols;
    else
        token.kind = eol;

    *cursor += token.length;
    return token;
}

static struct token tokens[MAX_TOKENIZED_LENGTH];
static int token_count;

static int tokenize_line(const char *line)
{
    token_count = 0;

    for (struct token token = get_token(&line); token.kind != eol;) {
        if (token_count == MAX_TOKENIZED_LENGTH)
            return -1;

        tokens[token_count++] = token;
        token = get_token(&line);
    }

    return 0;
}

static void highlight_line(void)
{
    bool set_variable_bold = (token_eq(&tokens[0], "extern") ||
                              token_eq(&tokens[0], "typedef"));
    bool set_word_bold = false;

    for (int i = 0; i < token_count; i++) {
        struct token *token = &tokens[i];

        if (token->kind == word) {
            if (set_word_bold) {
                set_word_bold = false;
                token->style = bold;
                continue;
            }

            if (token_eq(token, "struct") || token_eq(token, "union") ||
                token_eq(token, "enum")) {
                set_word_bold = true;
                continue;
            }

            if (token_eq(token, "void"))
                continue;

            if (i + 1 >= token_count)
                continue;

            struct token *next = &tokens[i + 1];

            if (next->text[0] == '(') {
                token->style = bold;
                continue;
            }

            if (strchr(",;[)", next->text[0])) {
                token->style = set_variable_bold ? bold : italic;
                continue;
            }

            continue;
        }

        if (token->kind == symbols) {
            set_word_bold = false;

            if (token_eq(token, "(*") && set_variable_bold)
                set_word_bold = true;
            if (token->text[0] == '(')
                set_variable_bold = false;

            if (i + 1 >= token_count)
                continue;

            struct token *next = &tokens[i + 1];

            if (token_eq(token, "#") && token_eq(next, "define")) {
                i++;
                set_word_bold = true;
                continue;
            }

            continue;
        }
    }
}

static void output_line(void)
{
    for (int i = 0; i < token_count; i++) {
        struct token *token = &tokens[i];

        switch (token->style) {
        case plain:
            set_font('P');
            put_text(token->text, token->length);
            continue;
        case bold:
            set_font('B');
            put_text(token->text, token->length);
            continue;
        case italic:
            set_font('I');
            put_text(token->text, token->length);
            continue;
        }
    }

    break_line();
}

void highlight_c(const char *line)
{
    if (*line == '\0') {
        push_paragraph();
        return;
    }

    if (tokenize_line(line) == -1) {
        put_text(line, strlen(line));
        break_line();
        return;
    }

    highlight_line();
    output_line();
}
