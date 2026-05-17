# CVM++

CVM++ is a lightweight, educational stack-based virtual machine and custom scripting language built from scratch in C++17. 
It features a complete compiler pipeline: a hand-written recursive descent parser, an AST-to-bytecode compiler, and a stack-based VM.

## Architecture

1. **Lexer**: Converts raw string input into a stream of tokens.
2. **Parser**: Parses tokens into an Abstract Syntax Tree (AST).
3. **Compiler**: Traverses the AST to emit a linear array of bytecode instructions.
4. **VM**: Executes the bytecode instructions using a value stack.

## Features

* Data types: Integers, Booleans
* Arithmetic: `+`, `-`, `*`, `/`
* Comparisons: `==`, `!=`, `<`, `>`, `<=`, `>=`
* Variables: Global declarations (`var x = 10;`) and assignment (`x = 20;`)
* Control Flow: `if / else`, `while` loops, block statements `{ ... }`
* Built-in functions: `print`
* Comments: `// line comment`

## Building

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running

### REPL
Start the interactive REPL:
```bash
./cvm
```

### Ahead-Of-Time (AOT) Compilation
Compile a `.cvm` script to a binary bytecode file (`.cvmb`):
```bash
./cvm -c ../examples/calculator.cvm calculator.cvmb
```

### Virtual Machine Execution
Run a compiled bytecode file on the VM:
```bash
./cvm -r calculator.cvmb
```

### JIT Script Runner
Run a `.cvm` script directly (compiles and runs in-memory):
```bash
./cvm ../examples/basic_math.cvm
```

## Bytecode and Execution
The VM operates on an array of `uint8_t` (opcodes) and uses a stack to evaluate expressions. For example, `1 + 2` compiles to:
`OP_CONSTANT 0` (loads 1)
`OP_CONSTANT 1` (loads 2)
`OP_ADD` (pops 2 and 1, pushes 3)
