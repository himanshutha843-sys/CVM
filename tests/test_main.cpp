#include <iostream>

extern void runLexerTests();
extern void runParserTests();
extern void runVMTests();

int main() {
    std::cout << "Running CVM++ Tests..." << std::endl;
    runLexerTests();
    runParserTests();
    runVMTests();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
