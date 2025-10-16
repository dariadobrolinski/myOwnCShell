#include <parse.h>

// helper function to append tokens to array
int appendToken(TokenArray *out, TokenKind kind, const char *text, size_t len) {
    
}

int parseLine(const char *input, TokenArray *out) {
    // reset TokenArray to empty
    static const TokenArray emptyStruct = {0};

    for (int i = 0; i < (strlen(input) - 1); i ++) {
        if (isspace((unsigned char) input[i])) continue;

        if (input[i] == ">" && input[i + 1] == ">") {

        }
    }
}