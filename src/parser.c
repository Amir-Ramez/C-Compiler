#include "../include/parser.h"
#include "../include/ast.h"
#include <limits.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static Parser_State parser_state;
static const char *token_type_to_string(Token_Type type) {
    switch (type) {
    case TOK_IDENTIFIER:
        return "identifier";
    case TOK_CONSTANT:
        return "integer constant";
    case TOK_INT:
        return "'int'";
    case TOK_VOID:
        return "'void'";
    case TOK_RETURN:
        return "'return'";
    case TOK_LPAREN:
        return "'('";
    case TOK_RPAREN:
        return "')'";
    case TOK_LBRACE:
        return "'{'";
    case TOK_RBRACE:
        return "'}'";
    case TOK_SEMICOLON:
        return "';'";
    case TOK_EOF:
        return "end of file";
    case TOK_ERROR:
        return "error token";
    default:
        return "unknown token";
    }
}
static void consume_token() {
    if (parser_state.current_token.type != TOK_EOF && parser_state.current_token.text) {
        free_token(parser_state.current_token);
    }
    parser_state.current_token = get_next_token();
}

static int check(Token_Type type) {
    return parser_state.current_token.type == type;
}

static int match(Token_Type type) {
    if (check(type)) {
        consume_token();
        return 1;
    }
    return 0;
}

static void parse_error(const char *msg, const char *want) {
    const char *current_token_name = token_type_to_string(parser_state.current_token.type);

    if (want) {
        fprintf(stderr, "Parse error: %s (expected %s, got %s)\n", msg, want, current_token_name);
    } else {
        fprintf(stderr, "Parse error: %s (got %s)\n", msg, current_token_name);
    }
    parser_state.had_error = 1;
}

static void expect(Token_Type type, const char *expected_desc) {
    if (!check(type)) {
        parse_error("Unexpected token", expected_desc);
    } else {
        consume_token();
    }
}

AST *parse_function();
AST *parse_statement();
AST *parse_expression();

AST *parse_program() {
    parser_state.had_error = 0;

    parser_state.current_token = get_next_token();

    AST *func = parse_function();
    if (!func || parser_state.had_error) {
        free_ast(func);

        // consume tokens to EOF
        while (!check(TOK_EOF))
            consume_token();
        return NULL;
    }

    if (!check(TOK_EOF)) {
        parse_error("extra tokens after function definition", "EOF");
        free_ast(func);
        while (!check(TOK_EOF))
            consume_token();
        return NULL;
    }

    return create_program(func);
}

AST *parse_function() {
    expect(TOK_INT, "int");

    if (parser_state.had_error)
        return NULL;

    if (!check(TOK_IDENTIFIER)) {
        parse_error("Function name must be identifier", "identifier");
        return NULL;
    }

    char *name = strdup(parser_state.current_token.text);
    consume_token();

    expect(TOK_LPAREN, "(");
    expect(TOK_VOID, "void");
    expect(TOK_RPAREN, ")");
    expect(TOK_LBRACE, "{");
    if (parser_state.had_error) {
        free(name);
        return NULL;
    }

    AST *stmt = parse_statement();
    if (parser_state.had_error) {
        free(name), free_ast(stmt);
        return NULL;
    }

    expect(TOK_RBRACE, "}");
    if (parser_state.had_error) {
        free(name), free_ast(stmt);
        return NULL;
    }

    AST *func = create_function(name, stmt);
    free(name);
    return func;
}

AST *parse_statement() {
    expect(TOK_RETURN, "return");
    if (parser_state.had_error)
        return NULL;

    AST *expr = parse_expression();
    if (!expr || parser_state.had_error) {
        free_ast(expr);
        return NULL;
    }

    expect(TOK_SEMICOLON, ";");
    if (parser_state.had_error) {
        free_ast(expr);
        return NULL;
    }
    return create_return(expr);
}

AST *parse_expression() {
    if (!check(TOK_CONSTANT)) {
        parse_error("expected constant expression", "integer constant");
        return NULL;
    }

    errno = 0;
    char *endptr = NULL;
    long sl = strtol(parser_state.current_token.text, &endptr, 10);

    if (endptr == parser_state.current_token.text || *endptr != '\0' ||
        (sl == LONG_MAX || sl == LONG_MIN) && errno == ERANGE) {
        parse_error("invalid integer literal", "valid integer");
        return NULL;
    }
    if (sl > INT_MAX || sl < INT_MIN) {
        parse_error("integer constant out of int range", "range of C int");
        return NULL;
    }
    consume_token();
    return create_constant((int)sl);
}
