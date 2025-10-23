#include "../include/parse.h"

// helper function to append tokens to array
int appendToken(TokenArray *out, TokenKind kind, const char *text, size_t len) {
    if (out -> count >= out -> capacity) {
        // inital allocation
        if (out -> capacity == 0) {
            out -> capacity = 16;
            out -> data = malloc(16 * sizeof(Token));

            //malloc failed
            if (!out -> data) return 1;
        } else {
            // need more space, double size
            size_t newCap = out -> capacity * 2;
            Token *newData = realloc(out -> data, newCap * sizeof(Token));

            // realloc failed
            if ()
        }
    }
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