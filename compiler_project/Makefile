CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./include

SRCS = src/main.cpp \
       src/token.cpp \
       src/lexer.cpp \
       src/ast.cpp \
       src/parser.cpp \
       src/symbol_table.cpp \
       src/semantic.cpp \
       src/ir.cpp \
       src/codegen.cpp

TARGET = compiler

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	./$(TARGET) tests/test1.src
	./$(TARGET) tests/test2.src
	./$(TARGET) tests/test3.src

# Break tests: some cases SHOULD fail (see tests/break/BREAK_TEST_REPORT.md)
test-break: $(TARGET)
	@echo ""
	@echo "========== BREAK TESTS (expected pass) =========="
	./$(TARGET) tests/break/01_valid_if_no_spaces.src
	./$(TARGET) tests/break/11_valid_for_loop.src
	./$(TARGET) tests/break/13_valid_precedence.src
	@echo ""
	@echo "========== BREAK TESTS (expected fail — errors OK) =========="
	-./$(TARGET) tests/break/02_lexer_invalid_char.src
	-./$(TARGET) tests/break/03_lexer_unclosed_string.src
	-./$(TARGET) tests/break/04_lexer_unclosed_comment.src
	-./$(TARGET) tests/break/05_parser_missing_semicolon.src
	-./$(TARGET) tests/break/06_parser_empty_statement.src
	-./$(TARGET) tests/break/07_parser_missing_expr.src
	-./$(TARGET) tests/break/08_parser_unclosed_paren.src
	-./$(TARGET) tests/break/09_return_outside_function.src
	-./$(TARGET) tests/break/10_lexer_float_split.src
	-./$(TARGET) tests/break/12_semantic_undeclared.src
	@echo ""
	@echo "Done. See tests/break/BREAK_TEST_REPORT.md for expected results."

.PHONY: all clean run test test-break
