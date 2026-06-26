#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include "ir.h"
#include <vector>

// ─────────────────────────────────────────────
//  AST → stack-machine IR code generator
// ─────────────────────────────────────────────
class CodeGenerator {
public:
    CodeGenerator() = default;

    std::vector<IRInstr> generate(ASTNode* root);

    void printIR(const std::vector<IRInstr>& code) const;

private:
    std::vector<IRInstr> code_;
    int                  labelCounter_;

    std::string freshLabel(const std::string& prefix);
    void emit(IROp op, const std::string& arg = "", const std::string& arg2 = "");

    void genProgram(ProgramNode* n);
    void genFuncDecl(FuncDeclNode* n);
    void genVarDecl(VarDeclNode* n);
    void genBlock(BlockNode* n);
    void genIf(IfStmtNode* n);
    void genWhile(WhileStmtNode* n);
    void genFor(ForStmtNode* n);
    void genReturn(ReturnStmtNode* n);
    void genPrint(PrintStmtNode* n);
    void genAssign(AssignStmtNode* n);
    void genExprStmt(ExprStmtNode* n);
    void genStmt(ASTNode* n);
    void genExpr(ASTNode* n);
};

#endif // CODEGEN_H
