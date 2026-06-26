#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symbol_table.h"
#include <vector>
#include <string>

// ─────────────────────────────────────────────
//  Semantic Analyzer
//  - Builds & checks the symbol table
//  - Detects undeclared variables, redeclarations
//  - Type-checks assignments and expressions
// ─────────────────────────────────────────────
class SemanticAnalyzer {
public:
    SemanticAnalyzer();

    // Analyse the whole AST. Returns false if errors were found.
    bool analyze(ASTNode* root);

    // Access collected errors
    const std::vector<std::string>& errors()   const { return errors_; }
    const std::vector<std::string>& warnings() const { return warnings_; }

    void printSymbolTable() const { table_.dump(); }

private:
    SymbolTable              table_;
    std::vector<std::string> errors_;
    std::vector<std::string> warnings_;
    std::string              currentFuncReturnType_;

    void error(const std::string& msg, int line);
    void warn (const std::string& msg, int line);

    // Visitors
    void visitProgram   (ProgramNode*);
    void visitFuncDecl  (FuncDeclNode*);
    void visitVarDecl   (VarDeclNode*);
    void visitBlock     (BlockNode*);
    void visitIf        (IfStmtNode*);
    void visitWhile     (WhileStmtNode*);
    void visitFor       (ForStmtNode*);
    void visitReturn    (ReturnStmtNode*);
    void visitPrint     (PrintStmtNode*);
    void visitAssign    (AssignStmtNode*);
    void visitExprStmt  (ExprStmtNode*);
    std::string visitExpr(ASTNode*);   // returns inferred type string
    void visitNode      (ASTNode*);
};

#endif // SEMANTIC_H
