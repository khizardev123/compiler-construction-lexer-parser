#include "ir.h"
#include <sstream>

std::string irOpToString(IROp op) {
    switch (op) {
        case IROp::LOAD_INT:       return "LOAD_INT";
        case IROp::LOAD_FLOAT:     return "LOAD_FLOAT";
        case IROp::LOAD_STRING:    return "LOAD_STRING";
        case IROp::LOAD_CHAR:      return "LOAD_CHAR";
        case IROp::LOAD_BOOL:      return "LOAD_BOOL";
        case IROp::LOAD_VAR:       return "LOAD_VAR";
        case IROp::STORE_VAR:      return "STORE_VAR";
        case IROp::BINARY:         return "BINARY";
        case IROp::UNARY:          return "UNARY";
        case IROp::CALL:           return "CALL";
        case IROp::PRINT:          return "PRINT";
        case IROp::LABEL:          return "LABEL";
        case IROp::JUMP:           return "JUMP";
        case IROp::JUMP_IF_FALSE:  return "JUMP_IF_FALSE";
        case IROp::RETURN:         return "RETURN";
        case IROp::FUNC_BEGIN:     return "FUNC_BEGIN";
        case IROp::FUNC_END:       return "FUNC_END";
        default:                   return "UNKNOWN";
    }
}

std::string IRInstr::toString() const {
    std::ostringstream oss;
    oss << irOpToString(op);
    if (!arg.empty())  oss << " " << arg;
    if (!arg2.empty()) oss << " " << arg2;
    return oss.str();
}
