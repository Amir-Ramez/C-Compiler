#ifndef PARSER_H
#define PARSER_H

#include "ast.h"
#include "lexer.h"

typedef struct {
    Token current_token;
    int had_error;
} Parser_State;

AST *parse_program();
AST *parse_function();
AST *parse_statement();
AST *parse_expression();

#endif
