#include "../include/lexer.h"
#include "../include/ast.h"
#include "../include/parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void print_tokens(FILE *fp) {
    init_lexer(fp);

    Token tok;
    do {
        tok = get_next_token();
        if (tok.type == TOK_ERROR) {
            fprintf(stderr, "Lexing error encountered. Halting.\n");
            break;
        }
        if (tok.type != TOK_EOF) {
            printf("Token: type=%d, text='%s'\n", tok.type, tok.text);
            free_token(tok);
        }
    } while (tok.type != TOK_EOF);
}

void parse_and_print_ast(FILE *fp) {
    init_lexer(fp);
    AST *root = parse_program();

    if (root) {
        printf("AST:\n");
        pretty_print(root);
        free_ast(root);
    } else {
        fprintf(stderr, "Parsing failed.\n");
    }
}

int main(int argc, char *argv[]) {
    char *source_file = NULL;
    int lex_mode = 0;
    int parse_mode = 0;

    if (argc < 2) {
        fprintf(stderr, "Error: not enough arguments");
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--lex") == 0) {
            lex_mode = 1;
        } else if (strcmp(argv[i], "--parse") == 0) {
            parse_mode = 1;
        } else if (strlen(argv[i]) > 2 && strcmp(argv[i] + strlen(argv[i]) - 2, ".c") == 0) {
            source_file = argv[i];
        } else {
            fprintf(stderr, "Unknown argument.\n");
            return EXIT_FAILURE;
        }
    }

    if (!lex_mode && !parse_mode) {
        parse_mode = 1;
    }

    if (!source_file) {
        fprintf(stderr, "Error: No source file specified\n");
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(source_file, "r");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", source_file);
        return EXIT_FAILURE;
    }

    if (lex_mode) {
        print_tokens(fp);
    } else if (parse_mode) {
        parse_and_print_ast(fp);
    }

    fclose(fp);
    return EXIT_SUCCESS;
}
