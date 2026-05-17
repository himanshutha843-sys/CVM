#include "test_framework.h"
#include "lexer.h"
#include "parser.h"

void runParserTests() {
    Lexer lexer("var x = 10;");
    auto tokens = lexer.scanTokens();
    Parser parser(tokens);
    auto stmts = parser.parse();
    
    ASSERT(stmts.size() == 1, "Should parse 1 statement");
}
