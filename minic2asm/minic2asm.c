#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "minic2asm.h"

Token next_token(Lexer *lexer) {
    // skip whitespace
    while (lexer->src[lexer->pos] != '\0' && isspace(lexer->src[lexer->pos])) {
        // next in array
        lexer->pos++;
    }

    // check for end of input
    char c = lexer->src[lexer->pos];
    if (c == '\0') return (Token){ TOK_EOF, 0 };

    // Check for multi digit numbers
    if (isdigit(c)) {
        int val = 0;
        while (isdigit(lexer->src[lexer->pos])) {
            val = val * 10 + (lexer->src[lexer->pos] - '0');
            lexer->pos++;
        }
        return (Token){ TOK_INT, val };
    }

    // Single-character operators
    lexer->pos++;
    switch (c) {
        case '+': return (Token){ TOK_PLUS, 0 };
        case '-': return (Token){ TOK_MINUS, 0 };
        case '*': return (Token){ TOK_STAR, 0 };
        case '/': return (Token){ TOK_SLASH, 0 };
        case '(': return (Token){ TOK_LPAREN, 0 };
        case ')': return (Token){ TOK_RPAREN, 0 };
        default:
            printf("Unknown character: %c\n", c);
            exit(1);
    }
}
