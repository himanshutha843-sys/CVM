#pragma once
#include "chunk.h"
#include <unordered_map>
#include <string>
#include <vector>

enum class InterpretResult {
    OK,
    COMPILE_ERROR,
    RUNTIME_ERROR
};

class VM {
public:
    VM();
    ~VM();

    InterpretResult interpret(const std::string& source);
    InterpretResult interpret(Chunk* chunk);
    std::unique_ptr<Chunk> compileSource(const std::string& source);

private:
    Chunk* chunk;
    uint8_t* ip;
    std::vector<Value> stack;
    std::unordered_map<std::string, Value> globals;

    void resetStack();
    void push(Value value);
    Value pop();
    Value peek(int distance) const;
    
    bool isFalsey(Value value) const;
    bool valuesEqual(Value a, Value b) const;
    void runtimeError(const std::string& message);

    InterpretResult run();
};
