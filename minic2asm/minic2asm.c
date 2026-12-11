#include <ctype.h>
#include <stdbool.h>
#include "minic2asm.h"

Token next_token(Lexer *lexer) {
    // skip whitespace
    while (lexer->src[lexer->pos] != '\0' && isspace(lexer->src[lexer->pos]) == true) {
        // next in array
        lexer->pos++;
        // check for end of input
    }
}