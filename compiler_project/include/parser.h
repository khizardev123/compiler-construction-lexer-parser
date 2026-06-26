#ifndef PARSER_H
#define PARSER_H

#include "token.h"
#include "ast.h"
#include <vector>
#include <stdexcept>
#include <string>

// ─────────────────────────────────────────────
//  Parse error exception
// ─────────────────────────────────────────────
class ParseError : public std::runtime_error {
public:
    int line, column;
    ParseError(const std::string& msg, int ln, int col)
        : std::runtime_error(msg), line(ln), column(col) {}
};

// ─────────────────────────────────────────────
//  Recursive-descent parser with panic-mode recovery
// ─────────────────────────────────────────────
class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    ASTNodePtr parse();

    const std::vector<std::string>& errors() const { return errors_; }
    bool hadErrors() const { return !errors_.empty(); }

private:
    std::vector<Token>       tokens_;
    size_t                   current_;
    std::vector<std::string> errors_;
    int                      functionDepth_;

    // ── Token navigation ────────────────────
    const Token& peek()     const;
    const Token& previous() const;
    bool         isAtEnd()  const;
    const Token& advance();
    bool         check(TokenType t) const;
    bool         match(TokenType t);
    bool         match(std::initializer_list<TokenType> types);
    const Token& expect(TokenType t, const std::string& msg);

    void parseError(const std::string& msg, int line, int column);
    void synchronize();

    bool isTypeKeyword(TokenType t) const;
    bool isDeclarationStart() const;
    std::string typeString(TokenType t) const;

    int  parseIntLiteral(const std::string& lexeme, int line, int column);
    double parseFloatLiteral(const std::string& lexeme, int line, int column);

    // ── Grammar rules ───────────────────────
    ASTNodePtr parseDeclaration();
    ASTNodePtr parseFuncDecl(const std::string& retType, const Token& nameTok);
    ASTNodePtr parseVarDecl(const std::string& type, const Token& nameTok, int typeLine);
    ASTNodePtr parseStatement();
    ASTNodePtr parseBlock();
    ASTNodePtr parseIfStmt();
    ASTNodePtr parseWhileStmt();
    ASTNodePtr parseForStmt();
    ASTNodePtr parseReturnStmt();
    ASTNodePtr parsePrintStmt();
    ASTNodePtr parseAssignOrExprStmt();

    ASTNodePtr parseExpr();
    ASTNodePtr parseLogicOr();
    ASTNodePtr parseLogicAnd();
    ASTNodePtr parseEquality();
    ASTNodePtr parseRelational();
    ASTNodePtr parseAddition();
    ASTNodePtr parseMultiplication();
    ASTNodePtr parseUnary();
    ASTNodePtr parsePrimary();
};

#endif // PARSER_H
