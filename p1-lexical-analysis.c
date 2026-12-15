#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    static const char *kw[] = {
        "auto", "break", "case", "char", "const", "continue", "default",
        "do", "double", "else", "enum", "extern", "float", "for", "goto",
        "if", "int", "long", "register", "return", "short", "signed",
        "sizeof", "static", "struct", "switch", "typedef", "union",
        "unsigned", "void", "volatile", "while", "_Bool", "_Complex",
        "_Imaginary", "inline", "restrict"
    };
    static const char *ops[] = {
        "<<=", ">>=", "...",
        "==", "!=", "<=", ">=", "&&", "||", "++", "--",
        "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "->", "<<", ">>"
    };

    FILE *fp = fopen("input.c", "rb");
    if (!fp) {
        perror("input.c");
        return 1;
    }

    char src[65536];
    size_t len = fread(src, 1, sizeof(src) - 1, fp);
    src[len] = '\0';
    fclose(fp);

    size_t i = 0, total = 0;
    while (src[i] != '\0') {
        if (isspace((unsigned char)src[i])) {
            i++;
        } else if (src[i] == '#') {
            size_t start = i;
            while (src[i] != '\0' && src[i] != '\n') {
                i++;
            }
            printf("%-14s -> %.*s\n", "PREPROCESSOR", (int)(i - start), src + start);
            total++;
        } else if (src[i] == '/' && src[i + 1] == '/') {
            while (src[i] != '\0' && src[i] != '\n') {
                i++;
            }
        } else if (src[i] == '/' && src[i + 1] == '*') {
            i += 2;
            while (src[i] != '\0' && !(src[i] == '*' && src[i + 1] == '/')) {
                i++;
            }
            if (src[i] != '\0') {
                i += 2;
            }
        } else if (src[i] == '"' || src[i] == '\'') {
            char q = src[i];
            size_t start = i++;
            while (src[i] != '\0' && src[i] != q) {
                if (src[i] == '\\' && src[i + 1] != '\0') {
                    i++;
                }
                i++;
            }
            if (src[i] == q) {
                i++;
            }
            printf("%-14s -> %.*s\n", q == '"' ? "STRING" : "CHAR", (int)(i - start), src + start);
            total++;
        } else if (isalpha((unsigned char)src[i]) || src[i] == '_') {
            size_t start = i;
            while (isalnum((unsigned char)src[i]) || src[i] == '_') {
                i++;
            }
            size_t n = i - start;
            bool found_kw = false;
            for (size_t k = 0; k < sizeof(kw) / sizeof(kw[0]); k++) {
                if (strlen(kw[k]) == n && strncmp(src + start, kw[k], n) == 0) {
                    found_kw = true;
                    break;
                }
            }
            printf("%-14s -> %.*s\n", found_kw ? "KEYWORD" : "IDENTIFIER", (int)n, src + start);
            total++;
        } else if (isdigit((unsigned char)src[i])) {
            size_t start = i;
            while (isalnum((unsigned char)src[i]) || src[i] == '.') {
                i++;
            }
            printf("%-14s -> %.*s\n", "NUMBER", (int)(i - start), src + start);
            total++;
        } else {
            size_t op_len = 0;
            for (size_t k = 0; k < sizeof(ops) / sizeof(ops[0]); k++) {
                size_t n = strlen(ops[k]);
                if (strncmp(src + i, ops[k], n) == 0) {
                    op_len = n;
                    break;
                }
            }
            if (op_len == 0 && strchr("+-*/%=<>!&|^~?:", src[i])) {
                op_len = 1;
            }

            if (op_len > 0) {
                printf("%-14s -> %.*s\n", "OPERATOR", (int)op_len, src + i);
                i += op_len;
            } else if (strchr(",;(){}[]", src[i])) {
                printf("%-14s -> %c\n", "SEPARATOR", src[i++]);
            } else {
                printf("%-14s -> %c\n", "UNKNOWN", src[i++]);
            }
            total++;
        }
    }

    printf("\nTotal tokens: %zu\n", total);
    return 0;
}
