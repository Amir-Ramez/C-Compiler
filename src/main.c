#include "../include/lexer.h"
#include "../include/ast.h"
#include "../include/parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char *source_file = NULL;

    if (argc < 2) {
        fprintf(stderr, "Error: not enough arguments");
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        if (strlen(argv[i]) > 2 && strcmp(argv[i] + strlen(argv[i]) - 2, ".c") == 0) {
            source_file = argv[i];
            break;
        }
    }

    if (!source_file) {
        fprintf(stderr, "Usage: %s <source-file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(source_file, "r");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", source_file);
        return EXIT_FAILURE;
    }

    init_lexer(fp);
    AST *root = parse_program();
    fclose(fp);

    if (!root) {
        return EXIT_FAILURE;
    }

    free_ast(root);
    return EXIT_SUCCESS;
}
