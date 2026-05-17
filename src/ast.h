#pragma once
#include "common.h"
#include "lexer.h"

class ExprVisitor;
class StmtVisitor;

class Expr {
public:
    virtual ~Expr() = default;
    virtual void accept(ExprVisitor& visitor) = 0;
};

using ExprPtr = std::unique_ptr<Expr>;

class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void accept(StmtVisitor& visitor) = 0;
};

using StmtPtr = std::unique_ptr<Stmt>;

// --- Visitors ---
class ExprVisitor {
public:
    virtual ~ExprVisitor() = default;
    virtual void visitBinaryExpr(class BinaryExpr* expr) = 0;
    virtual void visitGroupingExpr(class GroupingExpr* expr) = 0;
    virtual void visitLiteralExpr(class LiteralExpr* expr) = 0;
    virtual void visitUnaryExpr(class UnaryExpr* expr) = 0;
    virtual void visitVariableExpr(class VariableExpr* expr) = 0;
    virtual void visitAssignExpr(class AssignExpr* expr) = 0;
};

class StmtVisitor {
public:
    virtual ~StmtVisitor() = default;
    virtual void visitExpressionStmt(class ExpressionStmt* stmt) = 0;
    virtual void visitPrintStmt(class PrintStmt* stmt) = 0;
    virtual void visitVarStmt(class VarStmt* stmt) = 0;
    virtual void visitBlockStmt(class BlockStmt* stmt) = 0;
    virtual void visitIfStmt(class IfStmt* stmt) = 0;
    virtual void visitWhileStmt(class WhileStmt* stmt) = 0;
};

// --- Expressions ---
class BinaryExpr : public Expr {
public:
    ExprPtr left;
    Token op;
    ExprPtr right;
    
    BinaryExpr(ExprPtr left, Token op, ExprPtr right) : left(std::move(left)), op(std::move(op)), right(std::move(right)) {}
    void accept(ExprVisitor& visitor) override { visitor.visitBinaryExpr(this); }
};

class GroupingExpr : public Expr {
public:
    ExprPtr expression;
    
    GroupingExpr(ExprPtr expression) : expression(std::move(expression)) {}
    void accept(ExprVisitor& visitor) override { visitor.visitGroupingExpr(this); }
};

class LiteralExpr : public Expr {
public:
    std::string value;
    TokenType type;
    
    LiteralExpr(std::string value, TokenType type) : value(std::move(value)), type(type) {}
    void accept(ExprVisitor& visitor) override { visitor.visitLiteralExpr(this); }
};

class UnaryExpr : public Expr {
public:
    Token op;
    ExprPtr right;
    
    UnaryExpr(Token op, ExprPtr right) : op(std::move(op)), right(std::move(right)) {}
    void accept(ExprVisitor& visitor) override { visitor.visitUnaryExpr(this); }
};

class VariableExpr : public Expr {
public:
    Token name;
    
    VariableExpr(Token name) : name(std::move(name)) {}
    void accept(ExprVisitor& visitor) override { visitor.visitVariableExpr(this); }
};

class AssignExpr : public Expr {
public:
    Token name;
    ExprPtr value;
    
    AssignExpr(Token name, ExprPtr value) : name(std::move(name)), value(std::move(value)) {}
    void accept(ExprVisitor& visitor) override { visitor.visitAssignExpr(this); }
};

// --- Statements ---
class ExpressionStmt : public Stmt {
public:
    ExprPtr expression;
    
    ExpressionStmt(ExprPtr expression) : expression(std::move(expression)) {}
    void accept(StmtVisitor& visitor) override { visitor.visitExpressionStmt(this); }
};

class PrintStmt : public Stmt {
public:
    ExprPtr expression;
    
    PrintStmt(ExprPtr expression) : expression(std::move(expression)) {}
    void accept(StmtVisitor& visitor) override { visitor.visitPrintStmt(this); }
};

class VarStmt : public Stmt {
public:
    Token name;
    ExprPtr initializer;
    
    VarStmt(Token name, ExprPtr initializer) : name(std::move(name)), initializer(std::move(initializer)) {}
    void accept(StmtVisitor& visitor) override { visitor.visitVarStmt(this); }
};

class BlockStmt : public Stmt {
public:
    std::vector<StmtPtr> statements;
    
    BlockStmt(std::vector<StmtPtr> statements) : statements(std::move(statements)) {}
    void accept(StmtVisitor& visitor) override { visitor.visitBlockStmt(this); }
};

class IfStmt : public Stmt {
public:
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;
    
    IfStmt(ExprPtr condition, StmtPtr thenBranch, StmtPtr elseBranch)
        : condition(std::move(condition)), thenBranch(std::move(thenBranch)), elseBranch(std::move(elseBranch)) {}
    void accept(StmtVisitor& visitor) override { visitor.visitIfStmt(this); }
};

class WhileStmt : public Stmt {
public:
    ExprPtr condition;
    StmtPtr body;
    
    WhileStmt(ExprPtr condition, StmtPtr body) : condition(std::move(condition)), body(std::move(body)) {}
    void accept(StmtVisitor& visitor) override { visitor.visitWhileStmt(this); }
};
