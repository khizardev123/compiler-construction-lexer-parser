#ifndef AST_H
#define AST_H

#include "token.h"
#include <memory>
#include <vector>
#include <string>

// Forward declarations
struct ASTNode;
using ASTNodePtr = std::unique_ptr<ASTNode>;

// ─────────────────────────────────────────────
//  Node kinds — every AST node has one of these
// ─────────────────────────────────────────────
enum class NodeKind {
    // Statements
    PROGRAM,
    VAR_DECL,
    ASSIGN_STMT,
    IF_STMT,
    WHILE_STMT,
    FOR_STMT,
    RETURN_STMT,
    PRINT_STMT,
    BLOCK,
    EXPR_STMT,
    FUNC_DECL,
    FUNC_CALL,

    // Expressions
    BINARY_EXPR,
    UNARY_EXPR,
    IDENTIFIER,
    INT_LITERAL,
    FLOAT_LITERAL,
    STRING_LITERAL,
    CHAR_LITERAL,
    BOOL_LITERAL,
};

// ─────────────────────────────────────────────
//  Base AST node
// ─────────────────────────────────────────────
struct ASTNode {
    NodeKind kind;
    int      line;

    ASTNode(NodeKind k, int ln) : kind(k), line(ln) {}
    virtual ~ASTNode() = default;

    virtual std::string toString(int indent = 0) const = 0;
};

// ─────── Expressions ───────────────────────────

struct IntLiteralNode : public ASTNode {
    int value;
    IntLiteralNode(int v, int ln) : ASTNode(NodeKind::INT_LITERAL, ln), value(v) {}
    std::string toString(int indent = 0) const override;
};

struct FloatLiteralNode : public ASTNode {
    double value;
    FloatLiteralNode(double v, int ln) : ASTNode(NodeKind::FLOAT_LITERAL, ln), value(v) {}
    std::string toString(int indent = 0) const override;
};

struct StringLiteralNode : public ASTNode {
    std::string value;
    StringLiteralNode(const std::string& v, int ln) : ASTNode(NodeKind::STRING_LITERAL, ln), value(v) {}
    std::string toString(int indent = 0) const override;
};

struct CharLiteralNode : public ASTNode {
    char value;
    CharLiteralNode(char v, int ln) : ASTNode(NodeKind::CHAR_LITERAL, ln), value(v) {}
    std::string toString(int indent = 0) const override;
};

struct BoolLiteralNode : public ASTNode {
    bool value;
    BoolLiteralNode(bool v, int ln) : ASTNode(NodeKind::BOOL_LITERAL, ln), value(v) {}
    std::string toString(int indent = 0) const override;
};

struct IdentifierNode : public ASTNode {
    std::string name;
    IdentifierNode(const std::string& n, int ln) : ASTNode(NodeKind::IDENTIFIER, ln), name(n) {}
    std::string toString(int indent = 0) const override;
};

struct BinaryExprNode : public ASTNode {
    std::string  op;
    ASTNodePtr   left;
    ASTNodePtr   right;
    BinaryExprNode(const std::string& o, ASTNodePtr l, ASTNodePtr r, int ln)
        : ASTNode(NodeKind::BINARY_EXPR, ln), op(o), left(std::move(l)), right(std::move(r)) {}
    std::string toString(int indent = 0) const override;
};

struct UnaryExprNode : public ASTNode {
    std::string op;
    ASTNodePtr  operand;
    UnaryExprNode(const std::string& o, ASTNodePtr operand, int ln)
        : ASTNode(NodeKind::UNARY_EXPR, ln), op(o), operand(std::move(operand)) {}
    std::string toString(int indent = 0) const override;
};

struct FuncCallNode : public ASTNode {
    std::string               name;
    std::vector<ASTNodePtr>   args;
    FuncCallNode(const std::string& n, std::vector<ASTNodePtr> a, int ln)
        : ASTNode(NodeKind::FUNC_CALL, ln), name(n), args(std::move(a)) {}
    std::string toString(int indent = 0) const override;
};

// ─────── Statements ────────────────────────────

struct VarDeclNode : public ASTNode {
    std::string type;
    std::string name;
    ASTNodePtr  initializer;   // may be nullptr
    VarDeclNode(const std::string& t, const std::string& n, ASTNodePtr init, int ln)
        : ASTNode(NodeKind::VAR_DECL, ln), type(t), name(n), initializer(std::move(init)) {}
    std::string toString(int indent = 0) const override;
};

struct AssignStmtNode : public ASTNode {
    std::string target;
    ASTNodePtr  value;
    AssignStmtNode(const std::string& tgt, ASTNodePtr val, int ln)
        : ASTNode(NodeKind::ASSIGN_STMT, ln), target(tgt), value(std::move(val)) {}
    std::string toString(int indent = 0) const override;
};

struct BlockNode : public ASTNode {
    std::vector<ASTNodePtr> statements;
    BlockNode(std::vector<ASTNodePtr> stmts, int ln)
        : ASTNode(NodeKind::BLOCK, ln), statements(std::move(stmts)) {}
    std::string toString(int indent = 0) const override;
};

struct IfStmtNode : public ASTNode {
    ASTNodePtr condition;
    ASTNodePtr thenBranch;
    ASTNodePtr elseBranch;   // may be nullptr
    IfStmtNode(ASTNodePtr cond, ASTNodePtr thenB, ASTNodePtr elseB, int ln)
        : ASTNode(NodeKind::IF_STMT, ln),
          condition(std::move(cond)), thenBranch(std::move(thenB)), elseBranch(std::move(elseB)) {}
    std::string toString(int indent = 0) const override;
};

struct WhileStmtNode : public ASTNode {
    ASTNodePtr condition;
    ASTNodePtr body;
    WhileStmtNode(ASTNodePtr cond, ASTNodePtr b, int ln)
        : ASTNode(NodeKind::WHILE_STMT, ln), condition(std::move(cond)), body(std::move(b)) {}
    std::string toString(int indent = 0) const override;
};

struct ForStmtNode : public ASTNode {
    ASTNodePtr init;
    ASTNodePtr condition;
    ASTNodePtr update;
    ASTNodePtr body;
    ForStmtNode(ASTNodePtr i, ASTNodePtr c, ASTNodePtr u, ASTNodePtr b, int ln)
        : ASTNode(NodeKind::FOR_STMT, ln),
          init(std::move(i)), condition(std::move(c)), update(std::move(u)), body(std::move(b)) {}
    std::string toString(int indent = 0) const override;
};

struct ReturnStmtNode : public ASTNode {
    ASTNodePtr value;   // may be nullptr for void
    ReturnStmtNode(ASTNodePtr val, int ln)
        : ASTNode(NodeKind::RETURN_STMT, ln), value(std::move(val)) {}
    std::string toString(int indent = 0) const override;
};

struct PrintStmtNode : public ASTNode {
    ASTNodePtr expr;
    PrintStmtNode(ASTNodePtr e, int ln)
        : ASTNode(NodeKind::PRINT_STMT, ln), expr(std::move(e)) {}
    std::string toString(int indent = 0) const override;
};

struct ExprStmtNode : public ASTNode {
    ASTNodePtr expr;
    ExprStmtNode(ASTNodePtr e, int ln)
        : ASTNode(NodeKind::EXPR_STMT, ln), expr(std::move(e)) {}
    std::string toString(int indent = 0) const override;
};

struct FuncDeclNode : public ASTNode {
    std::string                               returnType;
    std::string                               name;
    std::vector<std::pair<std::string,std::string>> params;  // (type, name)
    ASTNodePtr                                body;
    FuncDeclNode(const std::string& rt, const std::string& n,
                 std::vector<std::pair<std::string,std::string>> p,
                 ASTNodePtr b, int ln)
        : ASTNode(NodeKind::FUNC_DECL, ln),
          returnType(rt), name(n), params(std::move(p)), body(std::move(b)) {}
    std::string toString(int indent = 0) const override;
};

struct ProgramNode : public ASTNode {
    std::vector<ASTNodePtr> declarations;
    ProgramNode(std::vector<ASTNodePtr> decls, int ln)
        : ASTNode(NodeKind::PROGRAM, ln), declarations(std::move(decls)) {}
    std::string toString(int indent = 0) const override;
};

#endif // AST_H
