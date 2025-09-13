#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

typedef enum {
    TOK_IDENTIFIER,
    TOK_CONSTANT,
    TOK_INT,
    TOK_VOID,
    TOK_RETURN,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_SEMICOLON,
    TOK_EOF,
    TOK_ERROR,
} Token_Type;

typedef struct {
    Token_Type type;
    char *text;
} Token;

void init_lexer(FILE *fp);
Token get_next_token();
void free_token(Token token);

#endif
