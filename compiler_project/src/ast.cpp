#include "ast.h"
#include <sstream>

static std::string indent_str(int indent) {
    return std::string(indent * 2, ' ');
}

// ─── Literals ──────────────────────────────────────────────────
std::string IntLiteralNode::toString(int indent) const {
    return indent_str(indent) + "IntLiteral(" + std::to_string(value) + ")";
}
std::string FloatLiteralNode::toString(int indent) const {
    std::ostringstream oss; oss << value;
    return indent_str(indent) + "FloatLiteral(" + oss.str() + ")";
}
std::string StringLiteralNode::toString(int indent) const {
    return indent_str(indent) + "StringLiteral(\"" + value + "\")";
}
std::string CharLiteralNode::toString(int indent) const {
    return indent_str(indent) + "CharLiteral('" + std::string(1, value) + "')";
}
std::string BoolLiteralNode::toString(int indent) const {
    return indent_str(indent) + "BoolLiteral(" + (value ? "true" : "false") + ")";
}
std::string IdentifierNode::toString(int indent) const {
    return indent_str(indent) + "Identifier(" + name + ")";
}

// ─── Expressions ───────────────────────────────────────────────
std::string BinaryExprNode::toString(int indent) const {
    std::string s = indent_str(indent) + "BinaryExpr(" + op + ")\n";
    s += left->toString(indent + 1) + "\n";
    s += right->toString(indent + 1);
    return s;
}
std::string UnaryExprNode::toString(int indent) const {
    std::string s = indent_str(indent) + "UnaryExpr(" + op + ")\n";
    s += operand->toString(indent + 1);
    return s;
}
std::string FuncCallNode::toString(int indent) const {
    std::string s = indent_str(indent) + "FuncCall(" + name + ")\n";
    for (const auto& a : args) s += a->toString(indent + 1) + "\n";
    if (!args.empty()) s.pop_back();
    return s;
}

// ─── Statements ────────────────────────────────────────────────
std::string VarDeclNode::toString(int indent) const {
    std::string s = indent_str(indent) + "VarDecl(" + type + " " + name + ")";
    if (initializer) s += "\n" + initializer->toString(indent + 1);
    return s;
}
std::string AssignStmtNode::toString(int indent) const {
    std::string s = indent_str(indent) + "Assign(" + target + ")\n";
    s += value->toString(indent + 1);
    return s;
}
std::string BlockNode::toString(int indent) const {
    std::string s = indent_str(indent) + "Block\n";
    for (const auto& stmt : statements) s += stmt->toString(indent + 1) + "\n";
    return s;
}
std::string IfStmtNode::toString(int indent) const {
    std::string s = indent_str(indent) + "IfStmt\n";
    s += indent_str(indent + 1) + "[condition]\n" + condition->toString(indent + 2) + "\n";
    s += indent_str(indent + 1) + "[then]\n"      + thenBranch->toString(indent + 2);
    if (elseBranch) s += "\n" + indent_str(indent + 1) + "[else]\n" + elseBranch->toString(indent + 2);
    return s;
}
std::string WhileStmtNode::toString(int indent) const {
    std::string s = indent_str(indent) + "WhileStmt\n";
    s += indent_str(indent + 1) + "[condition]\n" + condition->toString(indent + 2) + "\n";
    s += indent_str(indent + 1) + "[body]\n"      + body->toString(indent + 2);
    return s;
}
std::string ForStmtNode::toString(int indent) const {
    std::string s = indent_str(indent) + "ForStmt\n";
    if (init)      s += indent_str(indent + 1) + "[init]\n"      + init->toString(indent + 2) + "\n";
    if (condition) s += indent_str(indent + 1) + "[condition]\n" + condition->toString(indent + 2) + "\n";
    if (update)    s += indent_str(indent + 1) + "[update]\n"    + update->toString(indent + 2) + "\n";
    s += indent_str(indent + 1) + "[body]\n"   + body->toString(indent + 2);
    return s;
}
std::string ReturnStmtNode::toString(int indent) const {
    std::string s = indent_str(indent) + "ReturnStmt";
    if (value) s += "\n" + value->toString(indent + 1);
    return s;
}
std::string PrintStmtNode::toString(int indent) const {
    std::string s = indent_str(indent) + "PrintStmt\n";
    s += expr->toString(indent + 1);
    return s;
}
std::string ExprStmtNode::toString(int indent) const {
    return expr->toString(indent);
}
std::string FuncDeclNode::toString(int indent) const {
    std::string s = indent_str(indent) + "FuncDecl(" + returnType + " " + name + "(";
    for (size_t i = 0; i < params.size(); ++i) {
        s += params[i].first + " " + params[i].second;
        if (i + 1 < params.size()) s += ", ";
    }
    s += "))\n";
    s += body->toString(indent + 1);
    return s;
}
std::string ProgramNode::toString(int indent) const {
    std::string s = "Program\n";
    for (const auto& d : declarations) s += d->toString(indent + 1) + "\n";
    return s;
}
