#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <iostream>

// ─────────────────────────────────────────────
//  Symbol kinds
// ─────────────────────────────────────────────
enum class SymbolKind { VARIABLE, FUNCTION };

struct Symbol {
    std::string name;
    std::string type;
    SymbolKind  kind;
    int         scopeLevel;
    int         line;
};

// ─────────────────────────────────────────────
//  Scoped Symbol Table
//  Supports nested scopes (push/pop)
// ─────────────────────────────────────────────
class SymbolTable {
public:
    SymbolTable();

    void   pushScope();
    void   popScope();

    // Insert a symbol; throws if already declared in current scope
    void   insert(const Symbol& sym);

    // Lookup from innermost to outermost scope; returns nullptr if not found
    const Symbol* lookup(const std::string& name) const;

    // Print all symbols (for demonstration)
    void   dump() const;

    int    currentLevel() const { return static_cast<int>(scopes_.size()) - 1; }

private:
    using Scope = std::unordered_map<std::string, Symbol>;
    std::vector<Scope> scopes_;
};

#endif // SYMBOL_TABLE_H
