# CVM++ Project Report

## Overview
CVM++ is a custom stack-based Virtual Machine and compiler built entirely from scratch using C++17. The goal of this project was to understand language design, parsing techniques, bytecode generation, and virtual machine execution loops. 

As part of the final requirements, the execution pipeline was split into an Ahead-Of-Time (AOT) compiler and a standalone Virtual Machine to truly demonstrate the separation of concerns.

## Architecture

The project consists of four main phases:

### 1. Lexical Analysis (Scanner)
The `Lexer` reads raw source code (`.cvm`) character by character and groups them into meaningful `Token` objects (e.g., numbers, identifiers, operators, keywords). It handles whitespace and comment elimination.

### 2. Syntax Analysis (Parser)
The `Parser` is a hand-written Recursive Descent Parser. It consumes the tokens and builds an Abstract Syntax Tree (AST). The grammar rules are defined using standard precedence levels (Equality, Comparison, Term, Factor, Unary, Primary). It constructs AST nodes like `BinaryExpr`, `VarStmt`, `IfStmt`, and `WhileStmt`.

### 3. Compilation (AST to Bytecode)
The `Compiler` uses the Visitor Pattern to traverse the AST. For each node, it emits corresponding bytecode instructions (opcodes) into a `Chunk`. 
- Expressions are compiled into stack operations (e.g., push `a`, push `b`, execute `OP_ADD`).
- Control flow (`if`, `while`) is handled by emitting `OP_JUMP` and `OP_JUMP_IF_FALSE` instructions and calculating the correct offsets to patch into the chunk.
- Variables are managed via a global symbol table (`OP_DEFINE_GLOBAL`, `OP_GET_GLOBAL`, `OP_SET_GLOBAL`).

### 4. Virtual Machine Execution (VM)
The `VM` acts as the execution engine. It reads the serialized bytecode instructions sequentially, manipulating an internal value stack. 
To support AOT compilation, the `Chunk` class was upgraded with binary serialization (`saveToFile` and `loadFromFile`). 
- **Compilation Phase**: `cvm -c [file]` compiles the AST into bytecode, serializes the `Chunk` (including the code, line numbers, and constants pool), and saves it as a `.cvmb` binary file.
- **Execution Phase**: `cvm -r [file.cvmb]` deserializes the `.cvmb` file back into a `Chunk` and executes the opcodes on the stack-based VM.

## Sample Program (`calculator.cvm`)
A sample calculator script was written to demonstrate the language's arithmetic and loop capabilities. It initializes variables, performs all basic mathematical operations, and even calculates exponents using a `while` loop, as the language does not natively include an exponentiation operator.

## Conclusion
The development of CVM++ successfully demonstrates the core concepts of language design and low-level bytecode execution. Implementing the AOT compilation pipeline solidified the understanding of how modern compiled languages manage constants and binary structures independently of source parsing.
