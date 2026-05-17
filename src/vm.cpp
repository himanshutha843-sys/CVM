#include "vm.h"
#include "lexer.h"
#include "parser.h"
#include "compiler.h"
#include "opcodes.h"
#include "debug.h"
#include <iostream>

VM::VM() {
    resetStack();
}

VM::~VM() {}

void VM::resetStack() {
    stack.clear();
}

void VM::push(Value value) {
    stack.push_back(value);
}

Value VM::pop() {
    Value value = stack.back();
    stack.pop_back();
    return value;
}

Value VM::peek(int distance) const {
    return stack[stack.size() - 1 - distance];
}

bool VM::isFalsey(Value value) const {
    if (std::holds_alternative<bool>(value)) {
        return !std::get<bool>(value);
    }
    // In our simple VM, 0 is falsey, strings are never falsey
    if (std::holds_alternative<int>(value)) {
        return std::get<int>(value) == 0;
    }
    return false;
}

bool VM::valuesEqual(Value a, Value b) const {
    if (a.index() != b.index()) return false;
    
    if (std::holds_alternative<int>(a)) {
        return std::get<int>(a) == std::get<int>(b);
    } else if (std::holds_alternative<bool>(a)) {
        return std::get<bool>(a) == std::get<bool>(b);
    } else if (std::holds_alternative<std::string>(a)) {
        return std::get<std::string>(a) == std::get<std::string>(b);
    }
    return false;
}

void VM::runtimeError(const std::string& message) {
    std::cerr << message << std::endl;
    size_t instruction = ip - chunk->code.data() - 1;
    int line = chunk->lines[instruction];
    std::cerr << "[line " << line << "] in script" << std::endl;
    resetStack();
}

std::unique_ptr<Chunk> VM::compileSource(const std::string& source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();
    
    // Check for lexer errors
    for (const auto& token : tokens) {
        if (token.type == TokenType::ERROR) {
            std::cerr << "Lexical error at line " << token.line << ": " << token.lexeme << std::endl;
            return nullptr;
        }
    }
    
    Parser parser(tokens);
    std::vector<StmtPtr> statements = parser.parse();
    
    // If there were parsing errors, statements might be empty or incomplete
    if (statements.empty()) {
        return nullptr;
    }
    
    Compiler compiler;
    try {
        return compiler.compile(statements);
    } catch (const std::exception& e) {
        std::cerr << "Compile error: " << e.what() << std::endl;
        return nullptr;
    }
}

InterpretResult VM::interpret(const std::string& source) {
    auto compiledChunk = compileSource(source);
    if (!compiledChunk) {
        return InterpretResult::COMPILE_ERROR;
    }
    
    return interpret(compiledChunk.get());
}

InterpretResult VM::interpret(Chunk* chunk) {
    this->chunk = chunk;
    this->ip = chunk->code.data();
    
    return run();
}

InterpretResult VM::run() {
#define READ_BYTE() (*ip++)
#define READ_CONSTANT() (chunk->constants[READ_BYTE()])
#define READ_SHORT() \
    (ip += 2, (uint16_t)((ip[-2] << 8) | ip[-1]))

#define BINARY_OP(valueType, op) \
    do { \
        if (!std::holds_alternative<int>(peek(0)) || !std::holds_alternative<int>(peek(1))) { \
            runtimeError("Operands must be numbers."); \
            return InterpretResult::RUNTIME_ERROR; \
        } \
        int b = std::get<int>(pop()); \
        int a = std::get<int>(pop()); \
        push(valueType(a op b)); \
    } while (false)

    for (;;) {
        uint8_t instruction;
        switch (instruction = READ_BYTE()) {
            case OP_CONSTANT: {
                Value constant = READ_CONSTANT();
                push(constant);
                break;
            }
            case OP_ADD:      BINARY_OP(int, +); break;
            case OP_SUB:      BINARY_OP(int, -); break;
            case OP_MUL:      BINARY_OP(int, *); break;
            case OP_DIV:      BINARY_OP(int, /); break;
            case OP_GREATER:  BINARY_OP(bool, >); break;
            case OP_LESS:     BINARY_OP(bool, <); break;
            case OP_GREATER_EQUAL: BINARY_OP(bool, >=); break;
            case OP_LESS_EQUAL:    BINARY_OP(bool, <=); break;
            case OP_EQUAL: {
                Value b = pop();
                Value a = pop();
                push(valuesEqual(a, b));
                break;
            }
            case OP_NOT_EQUAL: {
                Value b = pop();
                Value a = pop();
                push(!valuesEqual(a, b));
                break;
            }
            case OP_NEGATE: {
                if (!std::holds_alternative<int>(peek(0))) {
                    runtimeError("Operand must be a number.");
                    return InterpretResult::RUNTIME_ERROR;
                }
                push(-std::get<int>(pop()));
                break;
            }
            case OP_NOT: {
                push(isFalsey(pop()));
                break;
            }
            case OP_PRINT: {
                printValue(pop());
                std::cout << std::endl;
                break;
            }
            case OP_POP: {
                pop();
                break;
            }
            case OP_DEFINE_GLOBAL: {
                Value name = READ_CONSTANT();
                globals[std::get<std::string>(name)] = peek(0);
                pop();
                break;
            }
            case OP_GET_GLOBAL: {
                Value name = READ_CONSTANT();
                std::string varName = std::get<std::string>(name);
                auto it = globals.find(varName);
                if (it == globals.end()) {
                    runtimeError("Undefined variable '" + varName + "'.");
                    return InterpretResult::RUNTIME_ERROR;
                }
                push(it->second);
                break;
            }
            case OP_SET_GLOBAL: {
                Value name = READ_CONSTANT();
                std::string varName = std::get<std::string>(name);
                if (globals.find(varName) == globals.end()) {
                    runtimeError("Undefined variable '" + varName + "'.");
                    return InterpretResult::RUNTIME_ERROR;
                }
                globals[varName] = peek(0);
                break;
            }
            case OP_JUMP: {
                uint16_t offset = READ_SHORT();
                ip += offset;
                break;
            }
            case OP_JUMP_IF_FALSE: {
                uint16_t offset = READ_SHORT();
                if (isFalsey(peek(0))) ip += offset;
                break;
            }
            case OP_LOOP: {
                uint16_t offset = READ_SHORT();
                ip -= offset;
                break;
            }
            case OP_HALT: {
                return InterpretResult::OK;
            }
        }
    }

#undef READ_BYTE
#undef READ_SHORT
#undef READ_CONSTANT
#undef BINARY_OP
}
