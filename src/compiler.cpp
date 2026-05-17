#include "compiler.h"

Compiler::Compiler() {}

std::unique_ptr<Chunk> Compiler::compile(const std::vector<StmtPtr>& statements) {
    currentChunk = std::make_unique<Chunk>();
    
    for (const auto& stmt : statements) {
        stmt->accept(*this);
    }
    
    emitByte(OP_HALT);
    return std::move(currentChunk);
}

void Compiler::emitByte(uint8_t byte) {
    currentChunk->writeChunk(byte, currentLine);
}

void Compiler::emitBytes(uint8_t byte1, uint8_t byte2) {
    emitByte(byte1);
    emitByte(byte2);
}

int Compiler::emitJump(uint8_t instruction) {
    emitByte(instruction);
    emitByte(0xff);
    emitByte(0xff);
    return currentChunk->code.size() - 2;
}

void Compiler::patchJump(int offset) {
    // -2 to adjust for the bytecode for the jump offset itself
    int jump = currentChunk->code.size() - offset - 2;
    
    if (jump > UINT16_MAX) {
        throw std::runtime_error("Too much code to jump over.");
    }
    
    currentChunk->code[offset] = (jump >> 8) & 0xff;
    currentChunk->code[offset + 1] = jump & 0xff;
}

void Compiler::emitLoop(int loopStart) {
    emitByte(OP_LOOP);
    
    int offset = currentChunk->code.size() - loopStart + 2;
    if (offset > UINT16_MAX) {
        throw std::runtime_error("Loop body too large.");
    }
    
    emitByte((offset >> 8) & 0xff);
    emitByte(offset & 0xff);
}

void Compiler::emitConstant(Value value) {
    int constant = currentChunk->addConstant(value);
    if (constant > 255) {
        throw std::runtime_error("Too many constants in one chunk.");
    }
    emitBytes(OP_CONSTANT, static_cast<uint8_t>(constant));
}

uint8_t Compiler::identifierConstant(const std::string& name) {
    int constant = currentChunk->addConstant(name);
    if (constant > 255) {
        throw std::runtime_error("Too many globals in one chunk.");
    }
    return static_cast<uint8_t>(constant);
}

// --- Expressions ---

void Compiler::visitBinaryExpr(BinaryExpr* expr) {
    expr->left->accept(*this);
    expr->right->accept(*this);
    
    switch (expr->op.type) {
        case TokenType::PLUS:          emitByte(OP_ADD); break;
        case TokenType::MINUS:         emitByte(OP_SUB); break;
        case TokenType::STAR:          emitByte(OP_MUL); break;
        case TokenType::SLASH:         emitByte(OP_DIV); break;
        case TokenType::BANG_EQUAL:    emitByte(OP_NOT_EQUAL); break;
        case TokenType::EQUAL_EQUAL:   emitByte(OP_EQUAL); break;
        case TokenType::GREATER:       emitByte(OP_GREATER); break;
        case TokenType::GREATER_EQUAL: emitByte(OP_GREATER_EQUAL); break;
        case TokenType::LESS:          emitByte(OP_LESS); break;
        case TokenType::LESS_EQUAL:    emitByte(OP_LESS_EQUAL); break;
        default: break; // Unreachable
    }
}

void Compiler::visitGroupingExpr(GroupingExpr* expr) {
    expr->expression->accept(*this);
}

void Compiler::visitLiteralExpr(LiteralExpr* expr) {
    if (expr->type == TokenType::FALSE_KW) emitConstant(false);
    else if (expr->type == TokenType::TRUE_KW) emitConstant(true);
    else if (expr->type == TokenType::NUMBER) emitConstant(std::stoi(expr->value));
}

void Compiler::visitUnaryExpr(UnaryExpr* expr) {
    expr->right->accept(*this);
    
    switch (expr->op.type) {
        case TokenType::MINUS: emitByte(OP_NEGATE); break;
        case TokenType::BANG:  emitByte(OP_NOT); break;
        default: break; // Unreachable
    }
}

void Compiler::visitVariableExpr(VariableExpr* expr) {
    uint8_t name = identifierConstant(expr->name.lexeme);
    emitBytes(OP_GET_GLOBAL, name);
}

void Compiler::visitAssignExpr(AssignExpr* expr) {
    expr->value->accept(*this);
    uint8_t name = identifierConstant(expr->name.lexeme);
    emitBytes(OP_SET_GLOBAL, name);
}

// --- Statements ---

void Compiler::visitExpressionStmt(ExpressionStmt* stmt) {
    stmt->expression->accept(*this);
    emitByte(OP_POP);
}

void Compiler::visitPrintStmt(PrintStmt* stmt) {
    stmt->expression->accept(*this);
    emitByte(OP_PRINT);
}

void Compiler::visitVarStmt(VarStmt* stmt) {
    uint8_t global = identifierConstant(stmt->name.lexeme);
    
    if (stmt->initializer != nullptr) {
        stmt->initializer->accept(*this);
    } else {
        // Default init to false if no initializer
        emitConstant(false);
    }
    
    emitBytes(OP_DEFINE_GLOBAL, global);
}

void Compiler::visitBlockStmt(BlockStmt* stmt) {
    for (const auto& internalStmt : stmt->statements) {
        internalStmt->accept(*this);
    }
}

void Compiler::visitIfStmt(IfStmt* stmt) {
    stmt->condition->accept(*this);
    
    int thenJump = emitJump(OP_JUMP_IF_FALSE);
    emitByte(OP_POP); // Pop condition
    
    stmt->thenBranch->accept(*this);
    
    int elseJump = emitJump(OP_JUMP);
    
    patchJump(thenJump);
    emitByte(OP_POP); // Pop condition for else branch too
    
    if (stmt->elseBranch != nullptr) {
        stmt->elseBranch->accept(*this);
    }
    
    patchJump(elseJump);
}

void Compiler::visitWhileStmt(WhileStmt* stmt) {
    int loopStart = currentChunk->code.size();
    
    stmt->condition->accept(*this);
    int exitJump = emitJump(OP_JUMP_IF_FALSE);
    
    emitByte(OP_POP); // Pop condition
    stmt->body->accept(*this);
    
    emitLoop(loopStart);
    
    patchJump(exitJump);
    emitByte(OP_POP); // Pop condition on exit
}
