#include "codegen.h"
#include <iostream>
#include <iomanip>
#include <sstream>

std::vector<IRInstr> CodeGenerator::generate(ASTNode* root) {
    code_.clear();
    labelCounter_ = 0;
    if (!root) return code_;
    if (root->kind == NodeKind::PROGRAM)
        genProgram(static_cast<ProgramNode*>(root));
    return code_;
}

std::string CodeGenerator::freshLabel(const std::string& prefix) {
    return prefix + "_" + std::to_string(++labelCounter_);
}

void CodeGenerator::emit(IROp op, const std::string& arg, const std::string& arg2) {
    code_.emplace_back(op, arg, arg2);
}

void CodeGenerator::printIR(const std::vector<IRInstr>& code) const {
    std::cout << "\n+--------------------------------------------------------+\n";
    std::cout <<   "|              INTERMEDIATE CODE (IR)                   |\n";
    std::cout <<   "+--------------------------------------------------------+\n";
    std::cout << std::left << "| " << std::setw(5) << "#"
              << std::setw(22) << "Opcode"
              << std::setw(20) << "Arg1"
              << "Arg2 |\n";
    std::cout << "+--------------------------------------------------------+\n";
    for (size_t i = 0; i < code.size(); ++i) {
        const auto& instr = code[i];
        std::cout << "| " << std::left << std::setw(5) << i
                  << std::setw(22) << irOpToString(instr.op)
                  << std::setw(20) << instr.arg
                  << instr.arg2 << " |\n";
    }
    std::cout << "+--------------------------------------------------------+\n";
}

void CodeGenerator::genProgram(ProgramNode* n) {
    for (auto& d : n->declarations)
        genStmt(d.get());
}

void CodeGenerator::genFuncDecl(FuncDeclNode* n) {
    emit(IROp::FUNC_BEGIN, n->name, n->returnType);
    for (auto& [pType, pName] : n->params)
        emit(IROp::STORE_VAR, pName, pType);   // parameters arrive as implicit locals
    genBlock(static_cast<BlockNode*>(n->body.get()));
    emit(IROp::FUNC_END, n->name);
}

void CodeGenerator::genVarDecl(VarDeclNode* n) {
    if (n->initializer) {
        genExpr(n->initializer.get());
        emit(IROp::STORE_VAR, n->name, n->type);
    } else {
        emit(IROp::STORE_VAR, n->name, n->type);   // implicit default (interpreter would zero-init)
    }
}

void CodeGenerator::genBlock(BlockNode* n) {
    for (auto& s : n->statements)
        genStmt(s.get());
}

void CodeGenerator::genIf(IfStmtNode* n) {
    std::string elseLbl  = freshLabel("else");
    std::string endLbl  = freshLabel("endif");

    genExpr(n->condition.get());
    emit(IROp::JUMP_IF_FALSE, elseLbl);

    genStmt(n->thenBranch.get());
    if (n->elseBranch) {
        emit(IROp::JUMP, endLbl);
        emit(IROp::LABEL, elseLbl);
        genStmt(n->elseBranch.get());
        emit(IROp::LABEL, endLbl);
    } else {
        emit(IROp::LABEL, elseLbl);
    }
}

void CodeGenerator::genWhile(WhileStmtNode* n) {
    std::string startLbl = freshLabel("while");
    std::string endLbl   = freshLabel("endwhile");

    emit(IROp::LABEL, startLbl);
    genExpr(n->condition.get());
    emit(IROp::JUMP_IF_FALSE, endLbl);
    genStmt(n->body.get());
    emit(IROp::JUMP, startLbl);
    emit(IROp::LABEL, endLbl);
}

void CodeGenerator::genFor(ForStmtNode* n) {
    std::string startLbl = freshLabel("forcond");
    std::string endLbl   = freshLabel("endfor");
    std::string updLbl   = freshLabel("forupd");

    if (n->init) genStmt(n->init.get());

    emit(IROp::LABEL, startLbl);
    if (n->condition) {
        genExpr(n->condition.get());
        emit(IROp::JUMP_IF_FALSE, endLbl);
    }
    genStmt(n->body.get());
    emit(IROp::LABEL, updLbl);
    if (n->update) genStmt(n->update.get());
    emit(IROp::JUMP, startLbl);
    emit(IROp::LABEL, endLbl);
}

void CodeGenerator::genReturn(ReturnStmtNode* n) {
    if (n->value) genExpr(n->value.get());
    emit(IROp::RETURN);
}

void CodeGenerator::genPrint(PrintStmtNode* n) {
    genExpr(n->expr.get());
    emit(IROp::PRINT);
}

void CodeGenerator::genAssign(AssignStmtNode* n) {
    genExpr(n->value.get());
    emit(IROp::STORE_VAR, n->target);
}

void CodeGenerator::genExprStmt(ExprStmtNode* n) {
    genExpr(n->expr.get());
}

void CodeGenerator::genStmt(ASTNode* n) {
    if (!n) return;
    switch (n->kind) {
        case NodeKind::FUNC_DECL:   genFuncDecl(static_cast<FuncDeclNode*>(n)); break;
        case NodeKind::VAR_DECL:    genVarDecl(static_cast<VarDeclNode*>(n)); break;
        case NodeKind::BLOCK:       genBlock(static_cast<BlockNode*>(n)); break;
        case NodeKind::IF_STMT:     genIf(static_cast<IfStmtNode*>(n)); break;
        case NodeKind::WHILE_STMT:  genWhile(static_cast<WhileStmtNode*>(n)); break;
        case NodeKind::FOR_STMT:    genFor(static_cast<ForStmtNode*>(n)); break;
        case NodeKind::RETURN_STMT: genReturn(static_cast<ReturnStmtNode*>(n)); break;
        case NodeKind::PRINT_STMT:  genPrint(static_cast<PrintStmtNode*>(n)); break;
        case NodeKind::ASSIGN_STMT: genAssign(static_cast<AssignStmtNode*>(n)); break;
        case NodeKind::EXPR_STMT:   genExprStmt(static_cast<ExprStmtNode*>(n)); break;
        default: break;
    }
}

void CodeGenerator::genExpr(ASTNode* n) {
    if (!n) return;
    switch (n->kind) {
        case NodeKind::INT_LITERAL:
            emit(IROp::LOAD_INT, std::to_string(static_cast<IntLiteralNode*>(n)->value));
            break;
        case NodeKind::FLOAT_LITERAL: {
            std::ostringstream oss;
            oss << static_cast<FloatLiteralNode*>(n)->value;
            emit(IROp::LOAD_FLOAT, oss.str());
            break;
        }
        case NodeKind::STRING_LITERAL:
            emit(IROp::LOAD_STRING, static_cast<StringLiteralNode*>(n)->value);
            break;
        case NodeKind::CHAR_LITERAL:
            emit(IROp::LOAD_CHAR, std::string(1, static_cast<CharLiteralNode*>(n)->value));
            break;
        case NodeKind::BOOL_LITERAL:
            emit(IROp::LOAD_BOOL, static_cast<BoolLiteralNode*>(n)->value ? "true" : "false");
            break;
        case NodeKind::IDENTIFIER:
            emit(IROp::LOAD_VAR, static_cast<IdentifierNode*>(n)->name);
            break;
        case NodeKind::BINARY_EXPR: {
            auto* b = static_cast<BinaryExprNode*>(n);
            genExpr(b->left.get());
            genExpr(b->right.get());
            emit(IROp::BINARY, b->op);
            break;
        }
        case NodeKind::UNARY_EXPR: {
            auto* u = static_cast<UnaryExprNode*>(n);
            genExpr(u->operand.get());
            emit(IROp::UNARY, u->op);
            break;
        }
        case NodeKind::FUNC_CALL: {
            auto* f = static_cast<FuncCallNode*>(n);
            for (auto& a : f->args) genExpr(a.get());
            emit(IROp::CALL, std::to_string(f->args.size()), f->name);
            break;
        }
        default:
            break;
    }
}
