#include "../include/ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void indent(int n) {
    for (int i = 0; i < n; i++) {
        printf("  ");
    }
}

AST *create_program(AST *function) {
    AST *node = calloc(1, sizeof(AST));
    node->type = AST_PROGRAM;
    node->program.function = function;
    return node;
}

AST *create_function(const char *name, AST *body) {
    AST *node = calloc(1, sizeof(AST));
    node->type = AST_FUNCTION;
    node->function.name = strdup(name);
    node->function.body = body;
    return node;
}

AST *create_return(AST *expr) {
    AST *node = calloc(1, sizeof(AST));
    node->type = AST_RETURN_STMT;
    node->return_stmt.expr = expr;
    return node;
}

AST *create_constant(int value) {
    AST *node = calloc(1, sizeof(AST));
    node->type = AST_CONSTANT;
    node->constant.value = value;
    return node;
}

static void pp(AST *node, int indent_level) {
    if (!node)
        return;
    indent(indent_level);

    switch (node->type) {
    case AST_PROGRAM:
        printf("Program(\n");
        pp(node->program.function, indent_level + 1);
        indent(indent_level);
        printf(")\n");
        break;

    case AST_FUNCTION:
        printf("Function(\n");
        indent(indent_level);
        printf("name=\"%s\",\n", node->function.name);
        indent(indent_level);
        printf("body=\n");
        pp(node->function.body, indent_level + 2);
        indent(indent_level);
        printf(")\n");
        break;

    case AST_RETURN_STMT:
        printf("Return(\n)");
        pp(node->return_stmt.expr, indent_level + 1);
        indent(indent_level);
        printf(")\n");
        break;

    case AST_CONSTANT:
        printf("Constant(%d)", node->constant.value);
        break;
    }
}

void pretty_print(AST *node) {
    pp(node, 0);
}

void free_ast(AST *node) {
    if (!node)
        return;
    switch (node->type) {
    case AST_PROGRAM:
        free_ast(node->program.function);
        break;
    case AST_FUNCTION:
        free(node->function.name);
        free_ast(node->function.body);
        break;
    case AST_RETURN_STMT:
        free_ast(node->return_stmt.expr);
        break;
    case AST_CONSTANT:
        break;
    }
    free(node);
}
