#include "token.h"

std::string Token::typeToString() const {
    switch (type) {
        case TokenType::INTEGER_LITERAL:  return "INTEGER_LITERAL";
        case TokenType::FLOAT_LITERAL:    return "FLOAT_LITERAL";
        case TokenType::STRING_LITERAL:   return "STRING_LITERAL";
        case TokenType::CHAR_LITERAL:     return "CHAR_LITERAL";
        case TokenType::IDENTIFIER:       return "IDENTIFIER";
        case TokenType::KW_INT:           return "KW_int";
        case TokenType::KW_FLOAT:         return "KW_float";
        case TokenType::KW_CHAR:          return "KW_char";
        case TokenType::KW_STRING:        return "KW_string";
        case TokenType::KW_IF:            return "KW_if";
        case TokenType::KW_ELSE:          return "KW_else";
        case TokenType::KW_WHILE:         return "KW_while";
        case TokenType::KW_FOR:           return "KW_for";
        case TokenType::KW_RETURN:        return "KW_return";
        case TokenType::KW_VOID:          return "KW_void";
        case TokenType::KW_TRUE:          return "KW_true";
        case TokenType::KW_FALSE:         return "KW_false";
        case TokenType::KW_PRINT:         return "KW_print";
        case TokenType::OP_PLUS:          return "OP_PLUS";
        case TokenType::OP_MINUS:         return "OP_MINUS";
        case TokenType::OP_MULTIPLY:      return "OP_MULTIPLY";
        case TokenType::OP_DIVIDE:        return "OP_DIVIDE";
        case TokenType::OP_MODULO:        return "OP_MODULO";
        case TokenType::OP_EQ:            return "OP_EQ";
        case TokenType::OP_NEQ:           return "OP_NEQ";
        case TokenType::OP_LT:            return "OP_LT";
        case TokenType::OP_GT:            return "OP_GT";
        case TokenType::OP_LTE:           return "OP_LTE";
        case TokenType::OP_GTE:           return "OP_GTE";
        case TokenType::OP_AND:           return "OP_AND";
        case TokenType::OP_OR:            return "OP_OR";
        case TokenType::OP_NOT:           return "OP_NOT";
        case TokenType::OP_ASSIGN:        return "OP_ASSIGN";
        case TokenType::LPAREN:           return "LPAREN";
        case TokenType::RPAREN:           return "RPAREN";
        case TokenType::LBRACE:           return "LBRACE";
        case TokenType::RBRACE:           return "RBRACE";
        case TokenType::LBRACKET:         return "LBRACKET";
        case TokenType::RBRACKET:         return "RBRACKET";
        case TokenType::SEMICOLON:        return "SEMICOLON";
        case TokenType::COMMA:            return "COMMA";
        case TokenType::DOT:              return "DOT";
        case TokenType::END_OF_FILE:      return "EOF";
        default:                          return "UNKNOWN";
    }
}
