#include <stdio.h>
#include "minic2asm.h"

int main(void){
    Lexer lexer = { .src = "10 + 20 * (3 - 1)", .pos = 0};
    Token tok;
    while ((tok = next_token(&lexer)).type != TOK_EOF) {
        printf("Token type: %d, value %d\n", tok.type, tok.value);
    }
    return 0;
}