#include "symbol_table.h"
#include <stdexcept>
#include <iostream>
#include <iomanip>

SymbolTable::SymbolTable() {
    pushScope();   // global scope
}

void SymbolTable::pushScope() {
    scopes_.emplace_back();
}

void SymbolTable::popScope() {
    if (scopes_.empty())
        throw std::runtime_error("SymbolTable: cannot pop empty scope stack");
    scopes_.pop_back();
}

void SymbolTable::insert(const Symbol& sym) {
    if (scopes_.empty())
        throw std::runtime_error("SymbolTable: no active scope");
    Scope& top = scopes_.back();
    if (top.count(sym.name))
        throw std::runtime_error("Symbol '" + sym.name + "' already declared in current scope (line " +
                                  std::to_string(sym.line) + ")");
    top[sym.name] = sym;
}

const Symbol* SymbolTable::lookup(const std::string& name) const {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        auto found = it->find(name);
        if (found != it->end()) return &found->second;
    }
    return nullptr;
}

void SymbolTable::dump() const {
    std::cout << "\n+------------------------------------------------------+\n";
    std::cout <<   "|            SYMBOL TABLE DUMP                        |\n";
    std::cout <<   "+------------------------------------------------------+\n";
    std::cout << std::left
              << "| " << std::setw(16) << "Name"
              << std::setw(10) << "Type"
              << std::setw(10) << "Kind"
              << std::setw(8)  << "Scope"
              << "Line |\n";
    std::cout << "+------------------------------------------------------+\n";
    for (int i = 0; i < (int)scopes_.size(); ++i) {
        for (const auto& kv : scopes_[i]) {
            const Symbol& s = kv.second;
            std::string kind = (s.kind == SymbolKind::FUNCTION) ? "func" : "var";
            std::cout << "| "
                      << std::left << std::setw(15) << s.name
                      << std::setw(10) << s.type
                      << std::setw(10) << kind
                      << std::setw(8)  << i
                      << s.line << "   |\n";
        }
    }
    std::cout << "+------------------------------------------------------+\n";
}
