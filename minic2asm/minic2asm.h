#ifndef MINIC2ASM_H
#define MINIC2ASM_H

#include <stddef.h>

// enumarated tokentypes
typedef enum {
    TOK_INT, // Integers
    TOK_PLUS, // +
    TOK_MINUS, // -
    TOK_STAR, // *
    TOK_SLASH, // /
    TOK_LPAREN, // (
    TOK_RPAREN, // )
    TOK_EOF // \0
} TokenType;

// value for TOK_INT
typedef struct {
    TokenType type;
    int value; // only used when type == TOK_INT
} Token;

// lexer struct
typedef struct {
    const char *src;
    size_t pos;
} Lexer;

// functions
Token next_token(Lexer *lexer);

#endif