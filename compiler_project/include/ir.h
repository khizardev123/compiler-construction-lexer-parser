#ifndef IR_H
#define IR_H

#include <string>
#include <vector>

// ─────────────────────────────────────────────
//  Simple stack-machine intermediate representation
// ─────────────────────────────────────────────
enum class IROp {
    LOAD_INT,
    LOAD_FLOAT,
    LOAD_STRING,
    LOAD_CHAR,
    LOAD_BOOL,
    LOAD_VAR,
    STORE_VAR,
    BINARY,
    UNARY,
    CALL,
    PRINT,
    LABEL,
    JUMP,
    JUMP_IF_FALSE,
    RETURN,
    FUNC_BEGIN,
    FUNC_END,
};

struct IRInstr {
    IROp        op;
    std::string arg;    // primary operand (value, name, label, operator)
    std::string arg2;   // secondary operand (e.g. function name for CALL)

    IRInstr(IROp o, std::string a = "", std::string b = "")
        : op(o), arg(std::move(a)), arg2(std::move(b)) {}

    std::string toString() const;
};

std::string irOpToString(IROp op);

#endif // IR_H
