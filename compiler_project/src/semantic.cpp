#include "semantic.h"
#include <iostream>

SemanticAnalyzer::SemanticAnalyzer() {}

bool SemanticAnalyzer::analyze(ASTNode* root) {
    if (!root) return false;
    visitNode(root);
    return errors_.empty();
}

void SemanticAnalyzer::error(const std::string& msg, int line) {
    errors_.push_back("[Semantic Error] Line " + std::to_string(line) + ": " + msg);
}
void SemanticAnalyzer::warn(const std::string& msg, int line) {
    warnings_.push_back("[Warning] Line " + std::to_string(line) + ": " + msg);
}

// ─── Dispatcher ────────────────────────────────────────────────
void SemanticAnalyzer::visitNode(ASTNode* node) {
    if (!node) return;
    switch (node->kind) {
        case NodeKind::PROGRAM:     visitProgram   (static_cast<ProgramNode*>   (node)); break;
        case NodeKind::FUNC_DECL:   visitFuncDecl  (static_cast<FuncDeclNode*>  (node)); break;
        case NodeKind::VAR_DECL:    visitVarDecl   (static_cast<VarDeclNode*>   (node)); break;
        case NodeKind::BLOCK:       visitBlock     (static_cast<BlockNode*>     (node)); break;
        case NodeKind::IF_STMT:     visitIf        (static_cast<IfStmtNode*>    (node)); break;
        case NodeKind::WHILE_STMT:  visitWhile     (static_cast<WhileStmtNode*> (node)); break;
        case NodeKind::FOR_STMT:    visitFor       (static_cast<ForStmtNode*>   (node)); break;
        case NodeKind::RETURN_STMT: visitReturn    (static_cast<ReturnStmtNode*>(node)); break;
        case NodeKind::PRINT_STMT:  visitPrint     (static_cast<PrintStmtNode*> (node)); break;
        case NodeKind::ASSIGN_STMT: visitAssign    (static_cast<AssignStmtNode*>(node)); break;
        case NodeKind::EXPR_STMT:   visitExprStmt  (static_cast<ExprStmtNode*>  (node)); break;
        default: visitExpr(node); break;
    }
}

// ─── Program ───────────────────────────────────────────────────
void SemanticAnalyzer::visitProgram(ProgramNode* n) {
    for (auto& d : n->declarations) visitNode(d.get());
}

// ─── Function Declaration ──────────────────────────────────────
void SemanticAnalyzer::visitFuncDecl(FuncDeclNode* n) {
    // Insert function into current (global) scope
    try {
        table_.insert({n->name, n->returnType, SymbolKind::FUNCTION,
                       table_.currentLevel(), n->line});
    } catch (std::runtime_error& e) {
        error(e.what(), n->line);
    }
    table_.pushScope();
    currentFuncReturnType_ = n->returnType;

    // Insert parameters
    for (auto& [pType, pName] : n->params) {
        try {
            table_.insert({pName, pType, SymbolKind::VARIABLE,
                           table_.currentLevel(), n->line});
        } catch (std::runtime_error& e) {
            error(e.what(), n->line);
        }
    }
    visitNode(n->body.get());
    table_.popScope();
    currentFuncReturnType_ = "";
}

// ─── Variable Declaration ──────────────────────────────────────
void SemanticAnalyzer::visitVarDecl(VarDeclNode* n) {
    if (n->initializer) visitExpr(n->initializer.get());
    try {
        table_.insert({n->name, n->type, SymbolKind::VARIABLE,
                       table_.currentLevel(), n->line});
    } catch (std::runtime_error& e) {
        error(e.what(), n->line);
    }
}

// ─── Block ─────────────────────────────────────────────────────
void SemanticAnalyzer::visitBlock(BlockNode* n) {
    table_.pushScope();
    for (auto& s : n->statements) visitNode(s.get());
    table_.popScope();
}

// ─── If ────────────────────────────────────────────────────────
void SemanticAnalyzer::visitIf(IfStmtNode* n) {
    visitExpr(n->condition.get());
    visitNode(n->thenBranch.get());
    if (n->elseBranch) visitNode(n->elseBranch.get());
}

// ─── While ─────────────────────────────────────────────────────
void SemanticAnalyzer::visitWhile(WhileStmtNode* n) {
    visitExpr(n->condition.get());
    visitNode(n->body.get());
}

// ─── For ───────────────────────────────────────────────────────
void SemanticAnalyzer::visitFor(ForStmtNode* n) {
    table_.pushScope();
    if (n->init)      visitNode(n->init.get());
    if (n->condition) visitExpr(n->condition.get());
    if (n->update)    visitNode(n->update.get());
    visitNode(n->body.get());
    table_.popScope();
}

// ─── Return ────────────────────────────────────────────────────
void SemanticAnalyzer::visitReturn(ReturnStmtNode* n) {
    if (n->value) visitExpr(n->value.get());
    if (currentFuncReturnType_ == "void" && n->value)
        warn("Return with value in void function", n->line);
    if (currentFuncReturnType_ != "void" && !n->value)
        warn("Return without value in non-void function", n->line);
}

// ─── Print ─────────────────────────────────────────────────────
void SemanticAnalyzer::visitPrint(PrintStmtNode* n) {
    visitExpr(n->expr.get());
}

// ─── Assignment ────────────────────────────────────────────────
void SemanticAnalyzer::visitAssign(AssignStmtNode* n) {
    const Symbol* sym = table_.lookup(n->target);
    if (!sym) error("Undeclared variable '" + n->target + "'", n->line);
    visitExpr(n->value.get());
}

// ─── ExprStmt ──────────────────────────────────────────────────
void SemanticAnalyzer::visitExprStmt(ExprStmtNode* n) {
    visitExpr(n->expr.get());
}

// ─── Expression type inference ─────────────────────────────────
std::string SemanticAnalyzer::visitExpr(ASTNode* node) {
    if (!node) return "void";
    switch (node->kind) {
        case NodeKind::INT_LITERAL:    return "int";
        case NodeKind::FLOAT_LITERAL:  return "float";
        case NodeKind::STRING_LITERAL: return "string";
        case NodeKind::CHAR_LITERAL:   return "char";
        case NodeKind::BOOL_LITERAL:   return "bool";

        case NodeKind::IDENTIFIER: {
            auto* n = static_cast<IdentifierNode*>(node);
            const Symbol* sym = table_.lookup(n->name);
            if (!sym) { error("Undeclared variable '" + n->name + "'", n->line); return "unknown"; }
            return sym->type;
        }
        case NodeKind::BINARY_EXPR: {
            auto* n = static_cast<BinaryExprNode*>(node);
            std::string lt = visitExpr(n->left.get());
            std::string rt = visitExpr(n->right.get());
            // Relational / logical → bool
            if (n->op == "==" || n->op == "!=" || n->op == "<"  ||
                n->op == ">"  || n->op == "<=" || n->op == ">=" ||
                n->op == "&&" || n->op == "||")
                return "bool";
            // Numeric promotion
            if (lt == "float" || rt == "float") return "float";
            return "int";
        }
        case NodeKind::UNARY_EXPR: {
            auto* n = static_cast<UnaryExprNode*>(node);
            std::string t = visitExpr(n->operand.get());
            if (n->op == "!") return "bool";
            return t;
        }
        case NodeKind::FUNC_CALL: {
            auto* n = static_cast<FuncCallNode*>(node);
            const Symbol* sym = table_.lookup(n->name);
            if (!sym) { error("Undeclared function '" + n->name + "'", n->line); return "unknown"; }
            for (auto& a : n->args) visitExpr(a.get());
            return sym->type;
        }
        default:
            visitNode(node);
            return "unknown";
    }
}
