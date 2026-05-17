#include "test_framework.h"
#include "lexer.h"

void runLexerTests() {
    Lexer lexer("var x = 10 + 2;");
    auto tokens = lexer.scanTokens();
    
    ASSERT(tokens.size() == 8, "Should have 8 tokens including EOF"); // var, x, =, 10, +, 2, ;, EOF
    ASSERT(tokens[0].type == TokenType::VAR, "First token is var");
    ASSERT(tokens[1].type == TokenType::IDENTIFIER, "Second token is identifier");
    ASSERT(tokens[1].lexeme == "x", "Identifier is x");
    ASSERT(tokens[2].type == TokenType::EQUAL, "Third token is =");
    ASSERT(tokens[3].type == TokenType::NUMBER, "Fourth token is NUMBER");
    ASSERT(tokens[3].lexeme == "10", "Number is 10");
    ASSERT(tokens[4].type == TokenType::PLUS, "Fifth token is +");
    ASSERT(tokens[5].type == TokenType::NUMBER, "Sixth token is NUMBER");
    ASSERT(tokens[6].type == TokenType::SEMICOLON, "Seventh token is ;");
}
