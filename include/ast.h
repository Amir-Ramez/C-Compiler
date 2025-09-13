#ifndef AST_H
#define AST_H

typedef enum { AST_PROGRAM, AST_FUNCTION, AST_RETURN_STMT, AST_CONSTANT } AST_Node_Type;

typedef struct AST AST;

typedef struct AST {
    AST_Node_Type type;
    union {
        struct {
            AST *function;
        } program;
        struct {
            char *name;
            struct AST *body;
        } function;
        struct {
            struct AST *expr;
        } return_stmt;
        struct {
            int value;
        } constant;
    };
} AST;

AST *create_program(AST *function);
AST *create_function(const char *name, AST *body);
AST *create_return(AST *expr);
AST *create_constant(int value);

void pretty_print(AST *node);
void free_ast(AST *node);

#endif
