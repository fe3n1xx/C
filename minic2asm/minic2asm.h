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

// nodetype enum
typedef enum {
    NODE_INT,
    NODE_BINOP
} NodeType;

// ASTNode struct
typedef struct ASTNode {
    NodeType type;
    int value; // used if NODE_INT
    TokenType op; // used if NODE_BINOP
    struct ASTNode *left; // l subtree
    struct ASTNode *right; // r subtree
} ASTNode;

// parser stuct
typedef struct {
    Lexer *lexer;
    Token current; // holds current lookahead token
} Parser;

// functions
Token next_token(Lexer *lexer);
ASTNode *parse_expr(Parser *parser);
ASTNode *new_int_node(int val);
ASTNode *new_binop_node(TokenType op, ASTNode *left, ASTNode *right);
void advance(Parser *p);
ASTNode *parse_factor(Parser *p);
ASTNode *parse_term(Parser *p);

#endif