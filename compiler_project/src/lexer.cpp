#include "lexer.h"
#include <stdexcept>
#include <cctype>
#include <sstream>

// ─────────────────────────────────────────────
//  Keyword map
// ─────────────────────────────────────────────
const std::unordered_map<std::string, TokenType> Lexer::keywords_ = {
    {"int",    TokenType::KW_INT},
    {"float",  TokenType::KW_FLOAT},
    {"char",   TokenType::KW_CHAR},
    {"string", TokenType::KW_STRING},
    {"if",     TokenType::KW_IF},
    {"else",   TokenType::KW_ELSE},
    {"while",  TokenType::KW_WHILE},
    {"for",    TokenType::KW_FOR},
    {"return", TokenType::KW_RETURN},
    {"void",   TokenType::KW_VOID},
    {"true",   TokenType::KW_TRUE},
    {"false",  TokenType::KW_FALSE},
    {"print",  TokenType::KW_PRINT},
};

// ─────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────
Lexer::Lexer(const std::string& source)
    : source_(source), pos_(0), line_(1), column_(1) {}

// ─────────────────────────────────────────────
//  Public interface
// ─────────────────────────────────────────────
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (!isAtEnd()) {
        skipWhitespaceAndComments();
        if (isAtEnd()) break;

        char c = current();

        if (std::isdigit(c)) {
            tokens.push_back(readNumber());
        } else if (c == '"') {
            tokens.push_back(readString());
        } else if (c == '\'') {
            tokens.push_back(readChar());
        } else if (std::isalpha(c) || c == '_') {
            tokens.push_back(readIdentifierOrKeyword());
        } else {
            Token tok = readOperatorOrDelimiter();
            if (tok.type == TokenType::UNKNOWN)
                throw std::runtime_error(
                    "Unknown character '" + tok.lexeme + "' at line " +
                    std::to_string(tok.line) + ", column " + std::to_string(tok.column));
            tokens.push_back(tok);
        }
    }
    tokens.emplace_back(TokenType::END_OF_FILE, "", line_, column_);
    return tokens;
}

// ─────────────────────────────────────────────
//  Navigation helpers
// ─────────────────────────────────────────────
char Lexer::current() const {
    if (isAtEnd()) return '\0';
    return source_[pos_];
}

char Lexer::peek(int offset) const {
    size_t idx = pos_ + offset;
    if (idx >= source_.size()) return '\0';
    return source_[idx];
}

char Lexer::advance() {
    char c = source_[pos_++];
    if (c == '\n') { ++line_; column_ = 1; }
    else           { ++column_; }
    return c;
}

bool Lexer::isAtEnd() const {
    return pos_ >= source_.size();
}

// ─────────────────────────────────────────────
//  Skip whitespace and both comment styles
// ─────────────────────────────────────────────
void Lexer::skipWhitespaceAndComments() {
    while (!isAtEnd()) {
        char c = current();
        if (std::isspace(c)) {
            advance();
        } else if (c == '/' && peek() == '/') {
            // Line comment — consume until newline
            while (!isAtEnd() && current() != '\n') advance();
        } else if (c == '/' && peek() == '*') {
            // Block comment — error if not closed before EOF
            int startLine = line_, startCol = column_;
            advance(); advance();   // consume /*
            bool closed = false;
            while (!isAtEnd()) {
                if (current() == '*' && peek() == '/') {
                    advance(); advance();   // consume */
                    closed = true;
                    break;
                }
                advance();
            }
            if (!closed)
                throw std::runtime_error(
                    "Unterminated block comment starting at line " +
                    std::to_string(startLine) + ", column " + std::to_string(startCol));
        } else {
            break;
        }
    }
}

// ─────────────────────────────────────────────
//  Read integer or float literal
// ─────────────────────────────────────────────
Token Lexer::readNumber() {
    int startLine = line_, startCol = column_;
    std::string lexeme;
    bool isFloat = false;

    while (!isAtEnd() && std::isdigit(current())) lexeme += advance();

    if (!isAtEnd() && current() == '.' && std::isdigit(peek())) {
        isFloat = true;
        lexeme += advance();   // consume '.'
        while (!isAtEnd() && std::isdigit(current())) lexeme += advance();
    }

    TokenType t = isFloat ? TokenType::FLOAT_LITERAL : TokenType::INTEGER_LITERAL;
    return Token(t, lexeme, startLine, startCol);
}

// ─────────────────────────────────────────────
//  Read string literal  "..."
// ─────────────────────────────────────────────
Token Lexer::readString() {
    int startLine = line_, startCol = column_;
    advance();   // consume opening "
    std::string value;

    while (!isAtEnd() && current() != '"') {
        if (current() == '\\') {
            advance();
            char esc = advance();
            switch (esc) {
                case 'n':  value += '\n'; break;
                case 't':  value += '\t'; break;
                case '"':  value += '"';  break;
                case '\\': value += '\\'; break;
                default:   value += esc;  break;
            }
        } else {
            value += advance();
        }
    }

    if (isAtEnd())
        throw std::runtime_error("Unterminated string at line " + std::to_string(startLine));

    advance();   // consume closing "
    return Token(TokenType::STRING_LITERAL, value, startLine, startCol);
}

// ─────────────────────────────────────────────
//  Read char literal  '.'
// ─────────────────────────────────────────────
Token Lexer::readChar() {
    int startLine = line_, startCol = column_;
    advance();   // consume opening '
    std::string value;

    if (current() == '\\') {
        advance();
        char esc = advance();
        switch (esc) {
            case 'n':  value = "\n"; break;
            case 't':  value = "\t"; break;
            case '\'': value = "'";  break;
            default:   value = std::string(1, esc); break;
        }
    } else {
        value += advance();
    }

    if (current() != '\'')
        throw std::runtime_error("Unterminated char literal at line " + std::to_string(startLine));
    advance();   // consume closing '

    return Token(TokenType::CHAR_LITERAL, value, startLine, startCol);
}

// ─────────────────────────────────────────────
//  Read identifier or keyword
// ─────────────────────────────────────────────
Token Lexer::readIdentifierOrKeyword() {
    int startLine = line_, startCol = column_;
    std::string lexeme;

    while (!isAtEnd() && (std::isalnum(current()) || current() == '_'))
        lexeme += advance();

    auto it = keywords_.find(lexeme);
    TokenType t = (it != keywords_.end()) ? it->second : TokenType::IDENTIFIER;
    return Token(t, lexeme, startLine, startCol);
}

// ─────────────────────────────────────────────
//  Read operator or delimiter
// ─────────────────────────────────────────────
Token Lexer::readOperatorOrDelimiter() {
    int startLine = line_, startCol = column_;
    char c = advance();

    // Two-character operators (use start position, not post-advance column)
    if (!isAtEnd()) {
        char next = current();
        if (c == '=' && next == '=') { advance(); return Token(TokenType::OP_EQ,  "==", startLine, startCol); }
        if (c == '!' && next == '=') { advance(); return Token(TokenType::OP_NEQ, "!=", startLine, startCol); }
        if (c == '<' && next == '=') { advance(); return Token(TokenType::OP_LTE, "<=", startLine, startCol); }
        if (c == '>' && next == '=') { advance(); return Token(TokenType::OP_GTE, ">=", startLine, startCol); }
        if (c == '&' && next == '&') { advance(); return Token(TokenType::OP_AND, "&&", startLine, startCol); }
        if (c == '|' && next == '|') { advance(); return Token(TokenType::OP_OR,  "||", startLine, startCol); }
    }

    // Single-character tokens
    switch (c) {
        case '+': return Token(TokenType::OP_PLUS,     "+",  startLine, startCol);
        case '-': return Token(TokenType::OP_MINUS,    "-",  startLine, startCol);
        case '*': return Token(TokenType::OP_MULTIPLY, "*",  startLine, startCol);
        case '/': return Token(TokenType::OP_DIVIDE,   "/",  startLine, startCol);
        case '%': return Token(TokenType::OP_MODULO,   "%",  startLine, startCol);
        case '<': return Token(TokenType::OP_LT,       "<",  startLine, startCol);
        case '>': return Token(TokenType::OP_GT,       ">",  startLine, startCol);
        case '!': return Token(TokenType::OP_NOT,      "!",  startLine, startCol);
        case '=': return Token(TokenType::OP_ASSIGN,   "=",  startLine, startCol);
        case '(': return Token(TokenType::LPAREN,      "(",  startLine, startCol);
        case ')': return Token(TokenType::RPAREN,      ")",  startLine, startCol);
        case '{': return Token(TokenType::LBRACE,      "{",  startLine, startCol);
        case '}': return Token(TokenType::RBRACE,      "}",  startLine, startCol);
        case '[': return Token(TokenType::LBRACKET,    "[",  startLine, startCol);
        case ']': return Token(TokenType::RBRACKET,    "]",  startLine, startCol);
        case ';': return Token(TokenType::SEMICOLON,   ";",  startLine, startCol);
        case ',': return Token(TokenType::COMMA,       ",",  startLine, startCol);
        case '.': return Token(TokenType::DOT,         ".",  startLine, startCol);
        default:
            return Token(TokenType::UNKNOWN, std::string(1, c), startLine, startCol);
    }
}
