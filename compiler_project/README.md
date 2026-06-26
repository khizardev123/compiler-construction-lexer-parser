# Mini Compiler — Lexer & Parser
### Compiler Construction Project | C / C++

---

## Overview

A complete compiler **front-end** implemented in C++17 that processes a custom
C-like language through four compilation phases:

```
Source Code  →  [Lexer]  →  Tokens  →  [Parser]  →  AST  →  [Semantic Analyzer]  →  IR
```

**Full technical report:** [PROJECT_REPORT.md](compiler_project/PROJECT_REPORT.md)

---

## Project Structure

```
compiler_project/
├── include/
│   ├── token.h          — Token types & Token struct
│   ├── lexer.h          — Lexer class declaration
│   ├── ast.h            — All AST node types
│   ├── parser.h         — Recursive-descent parser declaration
│   ├── symbol_table.h   — Scoped symbol table
│   └── semantic.h       — Semantic analyzer
├── src/
│   ├── token.cpp        — Token::typeToString()
│   ├── lexer.cpp        — Full lexer implementation
│   ├── ast.cpp          — AST node toString() methods
│   ├── parser.cpp       — Full recursive-descent parser
│   ├── symbol_table.cpp — Scoped symbol table implementation
│   ├── semantic.cpp     — Semantic analysis & type checking
│   └── main.cpp         — Driver: runs all three phases
├── tests/
│   ├── test1.src        — Variables & arithmetic
│   ├── test2.src        — Control flow (if/while/for)
│   └── test3.src        — Functions & recursion
└── Makefile
```

---

## Build & Run

```bash
# Compile
make

# Run demo (built-in source)
./compiler

# Run on a source file
./compiler tests/test1.src
./compiler tests/test2.src
./compiler tests/test3.src

# Run all tests
make test

# Clean
make clean
```

---

## Phase 1 — Lexical Analysis (Lexer)

**File:** `src/lexer.cpp`

The lexer converts raw source text into a flat stream of **tokens**.

### Supported Token Categories

| Category        | Examples                              |
|-----------------|---------------------------------------|
| Keywords        | `int float char string void if else while for return print` |
| Identifiers     | `myVar`, `factorial`, `sum`          |
| Integer Literal | `42`, `0`, `100`                      |
| Float Literal   | `3.14`, `2.0`                         |
| String Literal  | `"Hello, World!"`                     |
| Char Literal    | `'A'`, `'\n'`                         |
| Operators       | `+ - * / % == != < > <= >= && \|\| !` |
| Delimiters      | `( ) { } [ ] ; ,`                    |
| Assignment      | `=`                                   |

### Key Design Decisions
- **Single-pass** scanning with `pos_`, `line_`, `column_` tracking
- Handles **line comments** (`//`) and **block comments** (`/* */`)
- Escape sequences in strings and chars (`\n`, `\t`, `\\`, `\"`)
- Keyword recognition via **hash map** for O(1) lookup

---

## Phase 2 — Syntax Analysis (Parser)

**File:** `src/parser.cpp`

A hand-written **recursive-descent parser** that builds an **Abstract Syntax Tree (AST)**.

### Grammar (BNF Summary)

```
program        → declaration* EOF
declaration    → funcDecl | varDecl | statement
funcDecl       → type IDENT '(' params? ')' block
varDecl        → type IDENT ('=' expr)? ';'
statement      → ifStmt | whileStmt | forStmt | returnStmt
               | printStmt | block | assignStmt | exprStmt
block          → '{' declaration* '}'
ifStmt         → 'if' '(' expr ')' stmt ('else' stmt)?
whileStmt      → 'while' '(' expr ')' stmt
forStmt        → 'for' '(' init expr ';' update ')' stmt
expr           → logicOr
logicOr        → logicAnd ('||' logicAnd)*
logicAnd       → equality ('&&' equality)*
equality       → relational (('=='|'!=') relational)*
relational     → addition (('<'|'>'|'<='|'>=') addition)*
addition       → multiplication (('+'|'-') multiplication)*
multiplication → unary (('*'|'/'|'%') unary)*
unary          → ('!'|'-') unary | primary
primary        → INT | FLOAT | STRING | CHAR | BOOL
               | IDENT | IDENT '(' args ')' | '(' expr ')'
```

### AST Node Types

| Node | Description |
|------|-------------|
| `ProgramNode` | Root of the entire program |
| `FuncDeclNode` | Function declaration with params & body |
| `VarDeclNode` | Variable declaration with optional initializer |
| `BlockNode` | `{ ... }` compound statement |
| `IfStmtNode` | If / else statement |
| `WhileStmtNode` | While loop |
| `ForStmtNode` | For loop (init; cond; update) |
| `ReturnStmtNode` | Return statement |
| `PrintStmtNode` | Built-in print statement |
| `AssignStmtNode` | Variable assignment |
| `BinaryExprNode` | `a + b`, `x == y`, etc. |
| `UnaryExprNode` | `-x`, `!flag` |
| `FuncCallNode` | Function invocation |
| `IntLiteralNode` | Integer constant |
| `FloatLiteralNode` | Float constant |
| `StringLiteralNode` | String constant |
| `BoolLiteralNode` | `true` / `false` |

---

## Phase 3 — Semantic Analysis

**File:** `src/semantic.cpp`

Walks the AST and performs:

- **Symbol table construction** — inserts variables & functions with type info
- **Undeclared variable detection** — error if used before declared
- **Redeclaration detection** — error if declared twice in same scope
- **Scoped analysis** — `pushScope()`/`popScope()` for blocks, functions, for-loops
- **Basic type inference** — tracks expression types (int, float, string, bool)
- **Return type warnings** — warns on void function returning value, or non-void returning nothing
- **Numeric promotion** — float + int → float

### Symbol Table

The scoped symbol table maintains a **stack of hash maps**, one per scope level.
Lookup searches from innermost to outermost scope (lexical scoping).

---

## Supported Language Features

```c
// Data types
int x = 10;
float pi = 3.14;
char c = 'A';
string s = "hello";

// Arithmetic & logic
int result = (x + 5) * 2 / y % 3;
int b = x > 0 && y < 100;

// Control flow
if (x > 0) { ... } else { ... }
while (i < n) { ... }
for (int i = 0; i < n; i = i + 1) { ... }

// Functions (including recursion)
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// Built-in output
print(expression);
```

---

## What to Present

### 1. Architecture Overview
Show the three-phase pipeline diagram. Explain why each phase exists and what information it extracts.

### 2. Lexer Demo
Run `./compiler tests/test1.src` and walk through the token table output.  
Highlight: how keywords are distinguished from identifiers, how line/column tracking works, comment skipping.

### 3. Parser & AST Demo
Show the AST printout for the demo program.  
Walk through how `factorial(n - 1)` becomes nested `BinaryExpr` and `FuncCall` nodes.  
Explain operator precedence via the grammar hierarchy.

### 4. Semantic Analysis & Symbol Table
Run `./compiler tests/test3.src` and show the symbol table output.  
Demonstrate an error by editing a test to use an undeclared variable.

### 5. Error Handling
- Lexer: unterminated string → clear runtime error message
- Parser: missing `;` or `)` → ParseError with line & column
- Semantic: undeclared variable or redeclaration → specific error message

### 6. Code Walkthrough
Key files to show:
- `include/token.h` — the TokenType enum
- `src/lexer.cpp` — `readNumber()`, `readIdentifierOrKeyword()`
- `include/ast.h` — class hierarchy
- `src/parser.cpp` — `parseAddition()` showing precedence climbing
- `src/semantic.cpp` — `visitExpr()` showing type inference
