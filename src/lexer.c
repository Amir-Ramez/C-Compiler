#include "../include/lexer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *input_file;
static int cur_char;

static int next_char() {
    return cur_char = fgetc(input_file);
}

static void skip_whitespace() {
    while (cur_char != EOF && isspace(cur_char))
        next_char();
}

void init_lexer(FILE *fp) {
    input_file = fp;
    next_char();
}

Token get_next_token() {
    skip_whitespace();

    if (cur_char == EOF) {
        return (Token){TOK_EOF, NULL};
    }

    if (isalpha(cur_char) || cur_char == '_') {
        char buff[255];
        int len = 0;
        while ((isalnum(cur_char) || cur_char == '_') && len < 255) {
            buff[len++] = cur_char;
            next_char();
        }
        buff[len] = '\0';

        // boundary check
        if (isalnum(cur_char) || cur_char == '_') {
            fprintf(stderr, "Lexer error: '%s' not followed by word boundary\n", buff);
            return (Token){TOK_ERROR, NULL};
        }

        char *text = strdup(buff);
        Token_Type type = TOK_IDENTIFIER;
        if (strcmp(text, "int") == 0)
            type = TOK_INT;
        else if (strcmp(text, "void") == 0)
            type = TOK_VOID;
        else if (strcmp(text, "return") == 0)
            type = TOK_RETURN;
        return (Token){type, text};
    }

    if (isdigit(cur_char)) {
        char buff[255];
        int len = 0;
        while (isdigit(cur_char) && len < 255) {
            buff[len++] = cur_char;
            next_char();
        }
        buff[len] = '\0';

        if (isalnum(cur_char) || cur_char == '_') {
            fprintf(stderr, "Lexer error: '%s' not followed by word boundary\n", buff);
            return (Token){TOK_ERROR, NULL};
        }

        char *text = strdup(buff);
        return (Token){TOK_CONSTANT, text};
    }

    // single character tokens
    char c = cur_char;
    next_char();
    Token_Type type;
    switch (c) {
    case '(':
        type = TOK_LPAREN;
        break;
    case ')':
        type = TOK_RPAREN;
        break;
    case '{':
        type = TOK_LBRACE;
        break;
    case '}':
        type = TOK_RBRACE;
        break;
    case ';':
        type = TOK_SEMICOLON;
        break;
    default:
        fprintf(stderr, "Lexer error: unexpected character '%c'\n", c);
        return (Token){TOK_ERROR, NULL};
    }

    char *text = malloc(sizeof(char) * 2);
    text[0] = c;
    text[1] = '\0';
    return (Token){type, text};
}

void free_token(Token token) {
    free(token.text);
}
