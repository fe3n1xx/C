#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "minic2asm.h"

// Helper function

// create leaf node
ASTNode *new_int_node(int val) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_INT;
    node->value = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// create branch node
ASTNode *new_binop_node(TokenType op, ASTNode *left, ASTNode *right) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_BINOP;
    node->op = op;
    node->left = left;
    node->right = right;
    return node;
}

// advance function
void advance(Parser *p) {
    p->current = next_token(p->lexer);
}

// numbers and parenthesis
// numbers and parenthesis
ASTNode *parse_factor(Parser *p) {
    // Integer
    if (p->current.type == TOK_INT) {
        int val = p->current.value;
        advance(p);
        return new_int_node(val);
    } 
    // ( - L Parenthesis
    if (p->current.type == TOK_LPAREN) {
        advance(p); // consume '('
        ASTNode *node = parse_expr(p); // parse inner expression
        if (p->current.type != TOK_RPAREN) {
            fprintf(stderr, "Syntax error: expected ')'\n");
            exit(1);
        }
        advance(p); // consume ')'
        return node;
    }

    fprintf(stderr, "Syntax error: expected integer or '('\n");
    exit(1);
}

// handle * and /
ASTNode *parse_term(Parser *p) {
    //
}