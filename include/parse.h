#ifndef PARSE_H
#define PARSE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <stddef.h>

typedef enum TokenKind {
    TOKEN_WORD,          // simple command/argument text
    TOKEN_PIPE,          // |
    TOKEN_REDIR_IN,      // <
    TOKEN_REDIR_OUT,     // >
    TOKEN_REDIR_APPEND,  // >>
    TOKEN_BACKGROUND,    // &
    TOKEN_END            // sentinel marking end of token stream
} TokenKind;

typedef struct {
    TokenKind kind;
    char     *text;
    size_t    length;
} Token;

typedef struct {
    Token  *data;
    size_t  count;
    size_t  capacity;
} TokenArray;

int parseLine(const char *input, TokenArray *out);
void freeTokens(TokenArray *out);

#endif