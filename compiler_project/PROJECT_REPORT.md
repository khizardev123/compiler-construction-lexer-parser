# Compiler Construction Project — Technical Report

**Course:** Compiler Construction  
**Project:** Mini C-like Compiler Front-End (Lexer, Parser, AST, Semantic Analysis, IR)  
**Language:** C++17  
**Author:** Khizar  
**Repository:** [compiler-construction-lexer-parser](https://github.com/khizardev123/compiler-construction-lexer-parser)

---

## 1. Project Overview

This project implements the **front end** of a compiler for a small C-like language. Source code passes through four sequential phases:

```
Source Code  →  Lexer  →  Tokens  →  Parser  →  AST  →  Semantic Analyzer  →  IR Code Generator
```

The goal is to demonstrate core compiler construction concepts: lexical analysis, context-free parsing, abstract syntax trees, symbol tables, basic semantic checks, and intermediate code generation.

---

## 2. What Was Implemented

### Phase 1 — Lexical Analysis (`src/lexer.cpp`)

- Converts source text into a stream of tokens
- Tracks **line** and **column** for every token
- Supports:
  - **Keywords:** `int`, `float`, `char`, `string`, `void`, `if`, `else`, `while`, `for`, `return`, `print`, `true`, `false`
  - **Identifiers:** `[a-zA-Z_][a-zA-Z0-9_]*`
  - **Literals:** integers, floats, strings, characters
  - **Operators:** `+ - * / % == != < > <= >= && || ! =`
  - **Delimiters:** `( ) { } [ ] ; ,`
  - **Comments:** `//` line comments, `/* */` block comments
- **Error handling:** unknown characters, unterminated strings, unclosed block comments

**Why:** The lexer is the first compiler phase. It removes irrelevant text (whitespace, comments) and classifies meaningful units so the parser can work on a clean token stream.

---

### Phase 2 — Syntax Analysis (`src/parser.cpp`)

- Hand-written **recursive-descent parser** (no Yacc/Bison)
- Builds an **Abstract Syntax Tree (AST)** with statement and expression nodes
- **Operator precedence** (high → low): unary `! -` → `* / %` → `+ -` → comparisons → `== !=` → `&&` → `||`
- **Left associativity** for binary operators
- **Language constructs:**
  - Variable and function declarations
  - `if` / `else`, `while`, `for`
  - Assignment, `print`, `return`
  - Function calls and recursion
  - Blocks `{ ... }`
- **Panic-mode error recovery** at declaration level (continues after some syntax errors)
- Rejects `return` outside functions

**Why:** The parser checks that token sequences follow the language grammar and produces a tree structure that later phases can traverse.

---

### Phase 3 — Semantic Analysis (`src/semantic.cpp`, `src/symbol_table.cpp`)

- **Scoped symbol table** (stack of hash maps)
- Detects **undeclared variables** and **redeclarations**
- Inserts variables and functions with type information
- **Return-type warnings** for void vs non-void functions
- Basic **expression type inference** (int, float, string, char, bool)

**Why:** Syntax alone does not guarantee meaning. Semantic analysis catches errors like using a name before it is declared.

---

### Phase 4 — Intermediate Code Generation (`src/codegen.cpp`, `src/ir.cpp`)

- Translates AST into a **stack-machine IR**
- Opcodes include: `LOAD_INT`, `LOAD_VAR`, `STORE_VAR`, `BINARY`, `CALL`, `PRINT`, `JUMP`, `JUMP_IF_FALSE`, `LABEL`, `FUNC_BEGIN`, `FUNC_END`, `RETURN`
- Control flow (`if`, `while`, `for`) emits branch labels and jumps

**Why:** IR bridges analysis and a future backend (interpreter, assembler, or machine code generator). It shows how high-level constructs lower to simpler instructions.

---

## 3. Project Structure

```
compiler_project/
├── include/          # Headers (token, lexer, parser, ast, semantic, ir, codegen)
├── src/              # Implementations
├── tests/            # test1–test3 (main demo suite)
├── tests/break/      # Edge-case / negative tests + BREAK_TEST_REPORT.md
├── Makefile          # Build and test targets
├── README.md         # Build instructions
└── PROJECT_REPORT.md # This document
```

---

## 4. Design Decisions

| Decision | Reason |
|----------|--------|
| Recursive descent over parser generator | Easier to debug, direct AST construction, good for learning |
| Layered expression parsing | Implements precedence without left recursion |
| Keyword hash map | O(1) keyword lookup |
| `unique_ptr` for AST nodes | Automatic memory management, no manual `delete` |
| Separate token/lexer/parser modules | Clear separation of concerns, easier to present in viva |

---

## 5. Testing

### Main suite (`mingw32-make test`)

| Test | Covers |
|------|--------|
| `tests/test1.src` | Variables, arithmetic, float, string, `print` |
| `tests/test2.src` | `void main`, `while`, `if`/`else`, `for` |
| `tests/test3.src` | Functions, parameters, recursion (`power`) |

### Break suite (`mingw32-make test-break`)

See `tests/break/BREAK_TEST_REPORT.md` for inputs that should **pass** or **fail** at lexer, parser, or semantic phase.

---

## 6. Sample Output (test1)

- **49 tokens** from lexer  
- **AST:** declarations, `BinaryExpr`, `PrintStmt`  
- **Symbol table:** `x`, `y`, `sum`, `pi`, `area`, `msg`  
- **22 IR instructions**  
- **Errors: 0**

---

## 7. Known Limitations

- No machine code generation or interpreter execution
- No `bool` type declaration (literals `true`/`false` only)
- No arrays, pointers, or structs (though `[` `]` are lexed)
- Assignment not allowed inside expressions (`if (x = 1)` fails)
- Shallow type checking (e.g. `int x = "hi"` not rejected)
- Function calls not arity-checked

These are acceptable for an undergraduate **front-end** project.

---

## 8. How to Build and Run

**Requirements:** g++ with C++17, Make (or `mingw32-make` on Windows MSYS2)

```bash
cd compiler_project
export PATH=/c/msys64/mingw64/bin:$PATH   # Windows MSYS2 only
mingw32-make
./compiler tests/test1.src
mingw32-make test
mingw32-make test-break
```

---

## 9. Conclusion

This project successfully demonstrates a multi-phase compiler front end: from raw source through tokens, parse tree, symbol analysis, to stack-based IR. It satisfies typical **Compiler Construction** course requirements for lexical analysis, parsing, AST design, and semantic analysis, with optional IR as an extension toward code generation.

---

*For viva / demo: run `test1` (basics), `test3` (recursion + IR), and one break test showing a lexer error (`02_lexer_invalid_char.src`).*
