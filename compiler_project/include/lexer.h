#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>
#include <vector>
#include <unordered_map>

// ─────────────────────────────────────────────
//  Lexer — converts source text → token stream
// ─────────────────────────────────────────────
class Lexer {
public:
    explicit Lexer(const std::string& source);

    // Tokenise the entire source and return all tokens
    std::vector<Token> tokenize();

private:
    std::string source_;
    size_t      pos_;
    int         line_;
    int         column_;

    static const std::unordered_map<std::string, TokenType> keywords_;

    // Helpers
    char        current() const;
    char        peek(int offset = 1) const;
    char        advance();
    bool        isAtEnd() const;

    void        skipWhitespaceAndComments();

    Token       readNumber();
    Token       readString();
    Token       readChar();
    Token       readIdentifierOrKeyword();
    Token       readOperatorOrDelimiter();
};

#endif // LEXER_H
