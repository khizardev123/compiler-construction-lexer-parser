#include "parser.h"
#include <sstream>
#include <stdexcept>

// ─────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────
Parser::Parser(std::vector<Token> tokens)
    : tokens_(std::move(tokens)), current_(0), functionDepth_(0) {}

// ─────────────────────────────────────────────
//  Error recovery
// ─────────────────────────────────────────────
void Parser::parseError(const std::string& msg, int line, int column) {
    errors_.push_back("[Parse Error] Line " + std::to_string(line) +
                      ", col " + std::to_string(column) + ": " + msg);
}

bool Parser::isDeclarationStart() const {
    if (isTypeKeyword(peek().type)) return true;
    TokenType t = peek().type;
    return t == TokenType::KW_IF     || t == TokenType::KW_WHILE ||
           t == TokenType::KW_FOR    || t == TokenType::KW_RETURN ||
           t == TokenType::KW_PRINT  || t == TokenType::LBRACE ||
           t == TokenType::IDENTIFIER;
}

void Parser::synchronize() {
    // Always consume at least one token so we cannot stall on the same error token.
    if (!isAtEnd()) advance();
    while (!isAtEnd()) {
        if (peek().type == TokenType::SEMICOLON) { advance(); return; }
        if (isDeclarationStart()) return;
        advance();
    }
}

// ─────────────────────────────────────────────
//  Token navigation
// ─────────────────────────────────────────────
const Token& Parser::peek() const     { return tokens_[current_]; }
const Token& Parser::previous() const { return tokens_[current_ - 1]; }
bool         Parser::isAtEnd()  const { return peek().type == TokenType::END_OF_FILE; }

const Token& Parser::advance() {
    if (!isAtEnd()) ++current_;
    return previous();
}

bool Parser::check(TokenType t) const {
    if (isAtEnd()) return false;
    return peek().type == t;
}

bool Parser::match(TokenType t) {
    if (check(t)) { advance(); return true; }
    return false;
}

bool Parser::match(std::initializer_list<TokenType> types) {
    for (auto t : types) if (match(t)) return true;
    return false;
}

const Token& Parser::expect(TokenType t, const std::string& msg) {
    if (check(t)) return advance();
    const Token& tok = peek();
    throw ParseError(msg + " (got '" + tok.lexeme + "')", tok.line, tok.column);
}

bool Parser::isTypeKeyword(TokenType t) const {
    return t == TokenType::KW_INT   || t == TokenType::KW_FLOAT ||
           t == TokenType::KW_CHAR  || t == TokenType::KW_STRING ||
           t == TokenType::KW_VOID;
}

std::string Parser::typeString(TokenType t) const {
    switch (t) {
        case TokenType::KW_INT:    return "int";
        case TokenType::KW_FLOAT:  return "float";
        case TokenType::KW_CHAR:   return "char";
        case TokenType::KW_STRING: return "string";
        case TokenType::KW_VOID:   return "void";
        default:                   return "unknown";
    }
}

int Parser::parseIntLiteral(const std::string& lexeme, int line, int column) {
    try {
        size_t pos = 0;
        int value = std::stoi(lexeme, &pos);
        if (pos != lexeme.size())
            throw std::invalid_argument("trailing characters");
        return value;
    } catch (const std::exception&) {
        throw ParseError("Invalid integer literal '" + lexeme + "'", line, column);
    }
}

double Parser::parseFloatLiteral(const std::string& lexeme, int line, int column) {
    try {
        size_t pos = 0;
        double value = std::stod(lexeme, &pos);
        if (pos != lexeme.size())
            throw std::invalid_argument("trailing characters");
        return value;
    } catch (const std::exception&) {
        throw ParseError("Invalid float literal '" + lexeme + "'", line, column);
    }
}

// ─────────────────────────────────────────────
//  Entry point — declaration-level error recovery
// ─────────────────────────────────────────────
ASTNodePtr Parser::parse() {
    std::vector<ASTNodePtr> decls;
    while (!isAtEnd()) {
        try {
            if (auto decl = parseDeclaration())
                decls.push_back(std::move(decl));
        } catch (const ParseError& e) {
            parseError(e.what(), e.line, e.column);
            synchronize();
        }
    }
    return std::make_unique<ProgramNode>(std::move(decls), 1);
}

// ─────────────────────────────────────────────
//  Declaration
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseDeclaration() {
    if (isTypeKeyword(peek().type)) {
        std::string type = typeString(peek().type);
        int typeLine = peek().line;
        advance();   // consume type keyword

        expect(TokenType::IDENTIFIER, "Expected identifier after type");

        if (check(TokenType::LPAREN))
            return parseFuncDecl(type, previous());

        return parseVarDecl(type, previous(), typeLine);
    }
    return parseStatement();
}

// ─────────────────────────────────────────────
//  Variable declaration
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseVarDecl(const std::string& type, const Token& nameTok, int typeLine) {
    ASTNodePtr init = nullptr;
    if (match(TokenType::OP_ASSIGN))
        init = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after variable declaration");
    return std::make_unique<VarDeclNode>(type, nameTok.lexeme, std::move(init), typeLine);
}

// ─────────────────────────────────────────────
//  Function declaration
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseFuncDecl(const std::string& retType, const Token& nameTok) {
    expect(TokenType::LPAREN, "Expected '(' in function declaration");

    std::vector<std::pair<std::string,std::string>> params;
    while (!check(TokenType::RPAREN) && !isAtEnd()) {
        if (!isTypeKeyword(peek().type)) {
            const Token& tok = peek();
            throw ParseError("Expected parameter type", tok.line, tok.column);
        }
        std::string pType = typeString(peek().type);
        advance();
        expect(TokenType::IDENTIFIER, "Expected parameter name");
        params.emplace_back(pType, previous().lexeme);
        if (!match(TokenType::COMMA)) break;
    }
    expect(TokenType::RPAREN, "Expected ')' after parameters");

    ++functionDepth_;
    ASTNodePtr body = parseBlock();
    --functionDepth_;

    return std::make_unique<FuncDeclNode>(retType, nameTok.lexeme, std::move(params),
                                          std::move(body), nameTok.line);
}

// ─────────────────────────────────────────────
//  Statement dispatcher
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseStatement() {
    if (check(TokenType::LBRACE))    return parseBlock();
    if (check(TokenType::KW_IF))     return parseIfStmt();
    if (check(TokenType::KW_WHILE))  return parseWhileStmt();
    if (check(TokenType::KW_FOR))    return parseForStmt();
    if (check(TokenType::KW_RETURN)) {
        if (functionDepth_ == 0) {
            const Token& tok = peek();
            parseError("Return statement not allowed outside a function", tok.line, tok.column);
            advance();   // skip 'return'
            if (!check(TokenType::SEMICOLON)) parseExpr();
            if (check(TokenType::SEMICOLON)) advance();
            synchronize();
            return nullptr;
        }
        return parseReturnStmt();
    }
    if (check(TokenType::KW_PRINT))  return parsePrintStmt();
    return parseAssignOrExprStmt();
}

// ─────────────────────────────────────────────
//  Block  { stmt* }
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseBlock() {
    int ln = peek().line;
    expect(TokenType::LBRACE, "Expected '{'");

    std::vector<ASTNodePtr> stmts;
    while (!check(TokenType::RBRACE) && !isAtEnd()) {
        try {
            if (auto stmt = parseDeclaration())
                stmts.push_back(std::move(stmt));
        } catch (const ParseError& e) {
            parseError(e.what(), e.line, e.column);
            synchronize();
        }
    }
    expect(TokenType::RBRACE, "Expected '}'");
    return std::make_unique<BlockNode>(std::move(stmts), ln);
}

// ─────────────────────────────────────────────
//  if ( expr ) stmt [ else stmt ]
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseIfStmt() {
    int ln = peek().line;
    advance();   // consume 'if'
    expect(TokenType::LPAREN, "Expected '(' after 'if'");
    auto cond = parseExpr();
    expect(TokenType::RPAREN, "Expected ')' after if condition");
    auto thenB = parseStatement();
    ASTNodePtr elseB = nullptr;
    if (match(TokenType::KW_ELSE))
        elseB = parseStatement();
    return std::make_unique<IfStmtNode>(std::move(cond), std::move(thenB), std::move(elseB), ln);
}

// ─────────────────────────────────────────────
//  while ( expr ) stmt
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseWhileStmt() {
    int ln = peek().line;
    advance();   // consume 'while'
    expect(TokenType::LPAREN, "Expected '(' after 'while'");
    auto cond = parseExpr();
    expect(TokenType::RPAREN, "Expected ')' after while condition");
    auto body = parseStatement();
    return std::make_unique<WhileStmtNode>(std::move(cond), std::move(body), ln);
}

// ─────────────────────────────────────────────
//  for ( init ; cond ; update ) stmt
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseForStmt() {
    int ln = peek().line;
    advance();   // consume 'for'
    expect(TokenType::LPAREN, "Expected '(' after 'for'");

    ASTNodePtr init = nullptr;
    if (isTypeKeyword(peek().type)) {
        std::string type = typeString(peek().type);
        advance();
        expect(TokenType::IDENTIFIER, "Expected identifier in for-init");
        const Token& nameTok = previous();
        ASTNodePtr initExpr = nullptr;
        if (match(TokenType::OP_ASSIGN)) initExpr = parseExpr();
        expect(TokenType::SEMICOLON, "Expected ';' after for-init");
        init = std::make_unique<VarDeclNode>(type, nameTok.lexeme, std::move(initExpr), nameTok.line);
    } else if (!check(TokenType::SEMICOLON)) {
        init = parseAssignOrExprStmt();
    } else {
        expect(TokenType::SEMICOLON, "Expected ';' after for-init");
    }

    ASTNodePtr cond = nullptr;
    if (!check(TokenType::SEMICOLON))
        cond = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after for-condition");

    ASTNodePtr update = nullptr;
    if (check(TokenType::IDENTIFIER)) {
        const Token& nm = advance();
        expect(TokenType::OP_ASSIGN, "Expected '=' in for-update");
        auto val = parseExpr();
        update = std::make_unique<AssignStmtNode>(nm.lexeme, std::move(val), nm.line);
    }
    expect(TokenType::RPAREN, "Expected ')' after for-update");

    auto body = parseStatement();
    return std::make_unique<ForStmtNode>(std::move(init), std::move(cond),
                                          std::move(update), std::move(body), ln);
}

// ─────────────────────────────────────────────
//  return expr? ;
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseReturnStmt() {
    int ln = peek().line;
    advance();   // consume 'return'
    ASTNodePtr val = nullptr;
    if (!check(TokenType::SEMICOLON)) val = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after return");
    return std::make_unique<ReturnStmtNode>(std::move(val), ln);
}

// ─────────────────────────────────────────────
//  print ( expr ) ;
// ─────────────────────────────────────────────
ASTNodePtr Parser::parsePrintStmt() {
    int ln = peek().line;
    advance();   // consume 'print'
    expect(TokenType::LPAREN, "Expected '(' after 'print'");
    auto expr = parseExpr();
    expect(TokenType::RPAREN, "Expected ')' after print argument");
    expect(TokenType::SEMICOLON, "Expected ';' after print statement");
    return std::make_unique<PrintStmtNode>(std::move(expr), ln);
}

// ─────────────────────────────────────────────
//  Either   IDENT = expr ;   or   expr ;
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseAssignOrExprStmt() {
    if (check(TokenType::IDENTIFIER) && current_ + 1 < tokens_.size() &&
        tokens_[current_ + 1].type == TokenType::OP_ASSIGN)
    {
        const Token& nm = advance();   // identifier
        advance();                     // '='
        auto val = parseExpr();
        expect(TokenType::SEMICOLON, "Expected ';' after assignment");
        return std::make_unique<AssignStmtNode>(nm.lexeme, std::move(val), nm.line);
    }
    auto expr = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after expression statement");
    return std::make_unique<ExprStmtNode>(std::move(expr), expr->line);
}

// ─────────────────────────────────────────────
//  Expression hierarchy (precedence climbing)
// ─────────────────────────────────────────────
ASTNodePtr Parser::parseExpr()           { return parseLogicOr(); }

ASTNodePtr Parser::parseLogicOr() {
    auto left = parseLogicAnd();
    while (check(TokenType::OP_OR)) {
        int ln = peek().line;
        advance();
        auto right = parseLogicAnd();
        left = std::make_unique<BinaryExprNode>("||", std::move(left), std::move(right), ln);
    }
    return left;
}

ASTNodePtr Parser::parseLogicAnd() {
    auto left = parseEquality();
    while (check(TokenType::OP_AND)) {
        int ln = peek().line;
        advance();
        auto right = parseEquality();
        left = std::make_unique<BinaryExprNode>("&&", std::move(left), std::move(right), ln);
    }
    return left;
}

ASTNodePtr Parser::parseEquality() {
    auto left = parseRelational();
    while (check(TokenType::OP_EQ) || check(TokenType::OP_NEQ)) {
        int ln = peek().line;
        std::string op = peek().lexeme; advance();
        auto right = parseRelational();
        left = std::make_unique<BinaryExprNode>(op, std::move(left), std::move(right), ln);
    }
    return left;
}

ASTNodePtr Parser::parseRelational() {
    auto left = parseAddition();
    while (check(TokenType::OP_LT) || check(TokenType::OP_GT) ||
           check(TokenType::OP_LTE) || check(TokenType::OP_GTE)) {
        int ln = peek().line;
        std::string op = peek().lexeme; advance();
        auto right = parseAddition();
        left = std::make_unique<BinaryExprNode>(op, std::move(left), std::move(right), ln);
    }
    return left;
}

ASTNodePtr Parser::parseAddition() {
    auto left = parseMultiplication();
    while (check(TokenType::OP_PLUS) || check(TokenType::OP_MINUS)) {
        int ln = peek().line;
        std::string op = peek().lexeme; advance();
        auto right = parseMultiplication();
        left = std::make_unique<BinaryExprNode>(op, std::move(left), std::move(right), ln);
    }
    return left;
}

ASTNodePtr Parser::parseMultiplication() {
    auto left = parseUnary();
    while (check(TokenType::OP_MULTIPLY) || check(TokenType::OP_DIVIDE) ||
           check(TokenType::OP_MODULO)) {
        int ln = peek().line;
        std::string op = peek().lexeme; advance();
        auto right = parseUnary();
        left = std::make_unique<BinaryExprNode>(op, std::move(left), std::move(right), ln);
    }
    return left;
}

ASTNodePtr Parser::parseUnary() {
    if (check(TokenType::OP_NOT) || check(TokenType::OP_MINUS)) {
        int ln = peek().line;
        std::string op = peek().lexeme; advance();
        auto operand = parseUnary();
        return std::make_unique<UnaryExprNode>(op, std::move(operand), ln);
    }
    return parsePrimary();
}

ASTNodePtr Parser::parsePrimary() {
    int ln = peek().line;

    if (match(TokenType::INTEGER_LITERAL))
        return std::make_unique<IntLiteralNode>(
            parseIntLiteral(previous().lexeme, previous().line, previous().column), ln);

    if (match(TokenType::FLOAT_LITERAL))
        return std::make_unique<FloatLiteralNode>(
            parseFloatLiteral(previous().lexeme, previous().line, previous().column), ln);

    if (match(TokenType::STRING_LITERAL))
        return std::make_unique<StringLiteralNode>(previous().lexeme, ln);

    if (match(TokenType::CHAR_LITERAL)) {
        const std::string& lex = previous().lexeme;
        if (lex.empty())
            throw ParseError("Empty character literal", previous().line, previous().column);
        return std::make_unique<CharLiteralNode>(lex[0], ln);
    }

    if (match(TokenType::KW_TRUE))  return std::make_unique<BoolLiteralNode>(true,  ln);
    if (match(TokenType::KW_FALSE)) return std::make_unique<BoolLiteralNode>(false, ln);

    if (match(TokenType::IDENTIFIER)) {
        std::string name = previous().lexeme;
        if (match(TokenType::LPAREN)) {
            std::vector<ASTNodePtr> args;
            while (!check(TokenType::RPAREN) && !isAtEnd()) {
                args.push_back(parseExpr());
                if (!match(TokenType::COMMA)) break;
            }
            expect(TokenType::RPAREN, "Expected ')' after function arguments");
            return std::make_unique<FuncCallNode>(name, std::move(args), ln);
        }
        return std::make_unique<IdentifierNode>(name, ln);
    }

    if (match(TokenType::LPAREN)) {
        auto expr = parseExpr();
        expect(TokenType::RPAREN, "Expected ')' after grouped expression");
        return expr;
    }

    const Token& tok = peek();
    throw ParseError("Unexpected token '" + tok.lexeme + "'", tok.line, tok.column);
}
