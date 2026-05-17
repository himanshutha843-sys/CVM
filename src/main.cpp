#include "vm.h"
#include <iostream>
#include <fstream>
#include <sstream>

static void repl(VM& vm) {
    std::string line;
    std::cout << "CVM++ REPL (type Ctrl+C or Ctrl+D to exit)\n";
    for (;;) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            std::cout << std::endl;
            break;
        }
        if (line.empty()) continue;
        vm.interpret(line);
    }
}

static std::string readFile(const char* path) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Could not open file \"" << path << "\"." << std::endl;
        exit(74);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

static void runFile(VM& vm, const char* path) {
    std::string source = readFile(path);
    InterpretResult result = vm.interpret(source);
    
    if (result == InterpretResult::COMPILE_ERROR) exit(65);
    if (result == InterpretResult::RUNTIME_ERROR) exit(70);
}
static void compileFile(VM& vm, const char* sourcePath, const char* outPath) {
    std::string source = readFile(sourcePath);
    auto chunk = vm.compileSource(source);
    if (!chunk) {
        std::cerr << "Compilation failed." << std::endl;
        exit(65);
    }
    
    try {
        chunk->saveToFile(outPath);
        std::cout << "Successfully compiled to " << outPath << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed to save bytecode: " << e.what() << std::endl;
        exit(74);
    }
}

static void runBytecodeFile(VM& vm, const char* path) {
    try {
        auto chunk = Chunk::loadFromFile(path);
        InterpretResult result = vm.interpret(chunk.get());
        if (result == InterpretResult::COMPILE_ERROR) exit(65);
        if (result == InterpretResult::RUNTIME_ERROR) exit(70);
    } catch (const std::exception& e) {
        std::cerr << "Failed to load bytecode: " << e.what() << std::endl;
        exit(74);
    }
}

int main(int argc, const char* argv[]) {
    VM vm;
    
    if (argc == 1) {
        repl(vm);
    } else if (argc == 2) {
        runFile(vm, argv[1]);
    } else if (argc == 4 && std::string(argv[1]) == "-c") {
        compileFile(vm, argv[2], argv[3]);
    } else if (argc == 3 && std::string(argv[1]) == "-r") {
        runBytecodeFile(vm, argv[2]);
    } else {
        std::cerr << "Usage: cvm [path]" << std::endl;
        std::cerr << "       cvm -c [source.cvm] [output.cvmb]" << std::endl;
        std::cerr << "       cvm -r [bytecode.cvmb]" << std::endl;
        exit(64);
    }
    
    return 0;
}
