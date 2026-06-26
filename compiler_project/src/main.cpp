#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "codegen.h"

// ─────────────────────────────────────────────
//  Pretty-print a token table
// ─────────────────────────────────────────────
static void printTokens(const std::vector<Token>& tokens) {
    std::cout << "\n+--------------------------------------------------------+\n";
    std::cout <<   "|                    LEXER OUTPUT                       |\n";
    std::cout <<   "+--------------------------------------------------------+\n";
    std::cout << std::left
              << "| " << std::setw(6)  << "Line"
              << std::setw(6)  << "Col"
              << std::setw(22) << "Token Type"
              << std::setw(20) << "Lexeme"
              << " |\n";
    std::cout <<   "+--------------------------------------------------------+\n";
    for (const auto& tok : tokens) {
        if (tok.type == TokenType::END_OF_FILE) break;
        std::cout << "| "
                  << std::left << std::setw(6)  << tok.line
                  << std::setw(6)  << tok.column
                  << std::setw(22) << tok.typeToString()
                  << std::setw(20) << ("'" + tok.lexeme + "'")
                  << " |\n";
    }
    std::cout << "+--------------------------------------------------------+\n";
}

// ─────────────────────────────────────────────
//  Read file into string
// ─────────────────────────────────────────────
static std::string readFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) { std::cerr << "Cannot open file: " << path << "\n"; std::exit(1); }
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// ─────────────────────────────────────────────
//  Built-in demo source (used when no file given)
// ─────────────────────────────────────────────
static const char* DEMO_SOURCE = R"(
// ── Simple demo program ─────────────────────
int add(int a, int b) {
    return a + b;
}

int factorial(int n) {
    if (n <= 1) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

void main() {
    int x = 10;
    int y = 20;
    int sum = add(x, y);
    print(sum);

    // While loop
    int i = 0;
    while (i < 5) {
        print(i);
        i = i + 1;
    }

    // For loop
    for (int j = 0; j < 3; j = j + 1) {
        int val = j * 2;
        print(val);
    }

    // Factorial
    int result = factorial(5);
    print(result);

    // String & boolean
    string greeting = "Hello, Compiler!";
    print(greeting);
    int flag = 1;
    if (flag == 1) {
        print(42);
    }
}
)";

// ─────────────────────────────────────────────
//  Main entry point
// ─────────────────────────────────────────────
int main(int argc, char* argv[]) {
    std::string source;
    std::string filename = "<demo>";

    if (argc >= 2) {
        filename = argv[1];
        source = readFile(filename);
    } else {
        source = DEMO_SOURCE;
        std::cout << "No input file given — running built-in demo.\n";
        std::cout << "Usage: ./compiler <source_file.src>\n";
    }

    std::cout << "\n======================================================\n";
    std::cout << " Mini Compiler  |  File: " << filename << "\n";
    std::cout << "======================================================\n";

    // ── Phase 1: Lexing ─────────────────────
    std::cout << "\n[PHASE 1] Lexical Analysis\n";
    Lexer lexer(source);
    std::vector<Token> tokens;
    try {
        tokens = lexer.tokenize();
    } catch (const std::exception& e) {
        std::cerr << "Lexer Error: " << e.what() << "\n";
        return 1;
    }
    printTokens(tokens);
    std::cout << "  [OK] " << tokens.size() - 1 << " tokens produced.\n";

    // ── Phase 2: Parsing ────────────────────
    std::cout << "\n[PHASE 2] Syntax Analysis (Parsing)\n";
    Parser parser(tokens);
    ASTNodePtr ast;
    try {
        ast = parser.parse();
    } catch (const ParseError& e) {
        std::cerr << "\n  [ERROR] Parse Error at line " << e.line
                  << ", col " << e.column << ": " << e.what() << "\n";
        return 1;
    }

    for (const auto& err : parser.errors())
        std::cerr << "  " << err << "\n";

    if (parser.hadErrors()) {
        std::cout << "  [WARN] AST built with " << parser.errors().size()
                  << " parse error(s) (recovery attempted).\n";
    } else {
        std::cout << "  [OK] AST built successfully.\n";
    }

    std::cout << "\n-- Abstract Syntax Tree --------------------------------\n";
    std::cout << ast->toString() << "\n";

    // ── Phase 3: Semantic Analysis ──────────
    std::cout << "\n[PHASE 3] Semantic Analysis\n";
    SemanticAnalyzer sem;
    bool semOk = sem.analyze(ast.get());

    // Print warnings
    for (const auto& w : sem.warnings())
        std::cout << "  " << w << "\n";

    if (!semOk) {
        std::cout << "\n  Errors found:\n";
        for (const auto& e : sem.errors())
            std::cerr << "  " << e << "\n";
    } else {
        std::cout << "  [OK] Semantic analysis passed with no errors.\n";
    }

    // Print symbol table
    sem.printSymbolTable();

    // ── Phase 4: IR Code Generation ─────────
    std::cout << "\n[PHASE 4] Intermediate Code Generation\n";
    CodeGenerator codegen;
    auto ir = codegen.generate(ast.get());
    codegen.printIR(ir);
    std::cout << "  [OK] " << ir.size() << " IR instructions emitted.\n";

    const int totalErrors = static_cast<int>(parser.errors().size() + sem.errors().size());

    std::cout << "\n======================================================\n";
    std::cout << " Compilation phases complete.  Errors: "
              << totalErrors << "  Warnings: " << sem.warnings().size() << "\n";
    std::cout << "======================================================\n\n";

    return (parser.hadErrors() || !semOk) ? 1 : 0;
}
