# Break Test Suite — Expected Results

Use these tests in your project report / viva to show **what works** and **what fails correctly**.

## How to run

From the project root (Git Bash / MSYS2):

```bash
export PATH=/c/msys64/mingw64/bin:$PATH
mingw32-make test-break
```

Or run a single case:

```bash
./compiler tests/break/01_valid_if_no_spaces.src
```

Exit code `0` = compiler finished with no errors; `1` = errors reported.

---

## Test matrix

| File | Target phase | Expected result | What it proves |
|------|--------------|-----------------|----------------|
| `01_valid_if_no_spaces.src` | All | **PASS** | Lexer needs no spaces; `if(a>2){` parses |
| `02_lexer_invalid_char.src` | Lexer | **FAIL** | `@` rejected with lexer error |
| `03_lexer_unclosed_string.src` | Lexer | **FAIL** | Unterminated `"` detected |
| `04_lexer_unclosed_comment.src` | Lexer | **FAIL** | Unclosed `/*` detected |
| `05_parser_missing_semicolon.src` | Parser | **FAIL** | Missing `;` after decl |
| `06_parser_empty_statement.src` | Parser | **FAIL** | Lone `;` not in grammar |
| `07_parser_missing_expr.src` | Parser | **FAIL** | `int x = ;` invalid |
| `08_parser_unclosed_paren.src` | Parser | **FAIL** | Missing `)` in `if` |
| `09_return_outside_function.src` | Parser | **FAIL** | Global `return` rejected |
| `10_lexer_float_split.src` | Lexer/Parser | **FAIL** | `3.` not a valid float literal |
| `11_valid_for_loop.src` | All | **PASS** | `for (int j = ...)` works |
| `12_semantic_undeclared.src` | Semantic | **FAIL** (phase 3) | Undeclared name caught |
| `13_valid_precedence.src` | All | **PASS** | `*` binds tighter than `+` |

---

## Sample report wording

> We validated the front-end with positive tests (`test1`–`test3`) and a break suite (`tests/break/`). Valid programs produce tokens, AST, symbol table, and IR with exit code 0. Invalid inputs fail at the appropriate phase: lexical errors before parsing, syntax errors during AST construction, and semantic errors during symbol analysis. This matches the intended separation of compiler phases.

---

## Your viva demo script (5 minutes)

1. `./compiler tests/test1.src` — full pipeline, 0 errors  
2. `./compiler tests/break/01_valid_if_no_spaces.src` — your spacing style works  
3. `./compiler tests/break/02_lexer_invalid_char.src` — show lexer error  
4. `./compiler tests/break/12_semantic_undeclared.src` — parse OK, semantic error  
5. Open AST for `13_valid_precedence.src` — show `BinaryExpr(+)` with right child `BinaryExpr(*)`
