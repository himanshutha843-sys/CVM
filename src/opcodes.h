#pragma once
#include <cstdint>

enum OpCode : uint8_t {
    OP_CONSTANT,       // Load a constant
    OP_ADD,            // +
    OP_SUB,            // -
    OP_MUL,            // *
    OP_DIV,            // /
    OP_NEGATE,         // Unary -
    OP_PRINT,          // Print top of stack
    OP_POP,            // Pop top of stack
    OP_DEFINE_GLOBAL,  // Define a new global variable
    OP_GET_GLOBAL,     // Load global variable onto stack
    OP_SET_GLOBAL,     // Assign to existing global variable
    OP_EQUAL,          // ==
    OP_NOT_EQUAL,      // !=
    OP_LESS,           // <
    OP_LESS_EQUAL,     // <=
    OP_GREATER,        // >
    OP_GREATER_EQUAL,  // >=
    OP_NOT,            // Unary !
    OP_JUMP,           // Unconditional jump forward
    OP_JUMP_IF_FALSE,  // Jump forward if top of stack is false
    OP_LOOP,           // Unconditional jump backward
    OP_HALT            // End execution
};
