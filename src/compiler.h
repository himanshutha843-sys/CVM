#pragma once
#include "ast.h"
#include "chunk.h"
#include "opcodes.h"

class Compiler : public ExprVisitor, public StmtVisitor {
public:
    Compiler();
    std::unique_ptr<Chunk> compile(const std::vector<StmtPtr>& statements);

    void visitBinaryExpr(BinaryExpr* expr) override;
    void visitGroupingExpr(GroupingExpr* expr) override;
    void visitLiteralExpr(LiteralExpr* expr) override;
    void visitUnaryExpr(UnaryExpr* expr) override;
    void visitVariableExpr(VariableExpr* expr) override;
    void visitAssignExpr(AssignExpr* expr) override;

    void visitExpressionStmt(ExpressionStmt* stmt) override;
    void visitPrintStmt(PrintStmt* stmt) override;
    void visitVarStmt(VarStmt* stmt) override;
    void visitBlockStmt(BlockStmt* stmt) override;
    void visitIfStmt(IfStmt* stmt) override;
    void visitWhileStmt(WhileStmt* stmt) override;

private:
    std::unique_ptr<Chunk> currentChunk;
    int currentLine = 1;
    
    uint8_t identifierConstant(const std::string& name);

    void emitByte(uint8_t byte);
    void emitBytes(uint8_t byte1, uint8_t byte2);
    int emitJump(uint8_t instruction);
    void patchJump(int offset);
    void emitLoop(int loopStart);
    void emitConstant(Value value);
};
