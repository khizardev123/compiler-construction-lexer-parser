#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// ─────────────────────────────────────────────
//  All token types recognised by the lexer
// ─────────────────────────────────────────────
enum class TokenType {
    // Literals
    INTEGER_LITERAL,
    FLOAT_LITERAL,
    STRING_LITERAL,
    CHAR_LITERAL,

    // Identifiers & Keywords
    IDENTIFIER,
    KW_INT,
    KW_FLOAT,
    KW_CHAR,
    KW_STRING,
    KW_IF,
    KW_ELSE,
    KW_WHILE,
    KW_FOR,
    KW_RETURN,
    KW_VOID,
    KW_TRUE,
    KW_FALSE,
    KW_PRINT,

    // Arithmetic Operators
    OP_PLUS,        // +
    OP_MINUS,       // -
    OP_MULTIPLY,    // *
    OP_DIVIDE,      // /
    OP_MODULO,      // %

    // Relational Operators
    OP_EQ,          // ==
    OP_NEQ,         // !=
    OP_LT,          // <
    OP_GT,          // >
    OP_LTE,         // <=
    OP_GTE,         // >=

    // Logical Operators
    OP_AND,         // &&
    OP_OR,          // ||
    OP_NOT,         // !

    // Assignment
    OP_ASSIGN,      // =

    // Delimiters
    LPAREN,         // (
    RPAREN,         // )
    LBRACE,         // {
    RBRACE,         // }
    LBRACKET,       // [
    RBRACKET,       // ]
    SEMICOLON,      // ;
    COMMA,          // ,
    DOT,            // .

    // Special
    END_OF_FILE,
    UNKNOWN
};

// ─────────────────────────────────────────────
//  Token struct — carries type, lexeme, location
// ─────────────────────────────────────────────
struct Token {
    TokenType   type;
    std::string lexeme;
    int         line;
    int         column;

    Token(TokenType t, const std::string& lex, int ln, int col)
        : type(t), lexeme(lex), line(ln), column(col) {}

    std::string typeToString() const;
};

#endif // TOKEN_H
