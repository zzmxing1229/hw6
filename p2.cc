#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor : public ExprNodeVisitor {
public:
  void visit(Variable &) override {}
  void visit(IntegerConstant &) override {}
  void visit(FloatConstant &) override {}
  void visit(BooleanConstant &) override {}

  void visit(UnaryArithOp &node) override {
    node.getOperand().accept(*this);
    ExprType t = node.getOperand().getType();
    if (t == ExprType::Integer || t == ExprType::Float) {
      node.setType(t);
    } else {
      node.setType(ExprType::ErrorType);
    }
  }

  void visit(LogicalNotOp &node) override {
    node.getOperand().accept(*this);
    if (node.getOperand().getType() == ExprType::Boolean) {
      node.setType(ExprType::Boolean);
    } else {
      node.setType(ExprType::ErrorType);
    }
  }

  void visit(BinaryArithOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType l = node.getLHS().getType();
    ExprType r = node.getRHS().getType();
    if (l == ExprType::ErrorType || r == ExprType::ErrorType) {
      node.setType(ExprType::ErrorType);
      return;
    }
    bool lNum = (l == ExprType::Integer || l == ExprType::Float);
    bool rNum = (r == ExprType::Integer || r == ExprType::Float);
    if (!lNum || !rNum) {
      node.setType(ExprType::ErrorType);
    } else if (node.getOpKind() == OperatorKind::BinaryDivide) {
      node.setType(ExprType::Float);
    } else if (l == ExprType::Integer && r == ExprType::Integer) {
      node.setType(ExprType::Integer);
    } else {
      node.setType(ExprType::Float);
    }
  }

  void visit(EqualityOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType l = node.getLHS().getType();
    ExprType r = node.getRHS().getType();
    if (l == ExprType::ErrorType || r == ExprType::ErrorType || l != r) {
      node.setType(ExprType::ErrorType);
    } else {
      node.setType(ExprType::Boolean);
    }
  }

  void visit(RelationalOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType l = node.getLHS().getType();
    ExprType r = node.getRHS().getType();
    if (l == ExprType::ErrorType || r == ExprType::ErrorType) {
      node.setType(ExprType::ErrorType);
      return;
    }
    bool lNum = (l == ExprType::Integer || l == ExprType::Float);
    bool rNum = (r == ExprType::Integer || r == ExprType::Float);
    if (lNum && rNum) {
      node.setType(ExprType::Boolean);
    } else {
      node.setType(ExprType::ErrorType);
    }
  }

  void visit(BinaryLogicalOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    if (node.getLHS().getType() == ExprType::Boolean &&
        node.getRHS().getType() == ExprType::Boolean) {
      node.setType(ExprType::Boolean);
    } else {
      node.setType(ExprType::ErrorType);
    }
  }

  void visit(ConditionalOp &node) override {
    node.getCondition().accept(*this);
    node.getExprTrue().accept(*this);
    node.getExprFalse().accept(*this);
    ExprType c = node.getCondition().getType();
    ExprType t = node.getExprTrue().getType();
    ExprType f = node.getExprFalse().getType();
    if (c == ExprType::ErrorType || t == ExprType::ErrorType || f == ExprType::ErrorType) {
      node.setType(ExprType::ErrorType);
      return;
    }
    if (c == ExprType::Boolean && t == f) {
      node.setType(t);
    } else {
      node.setType(ExprType::ErrorType);
    }
  }
};

void typeCheck(Expr &expr) {
  TypeCheckVisitor visitor;
  expr.accept(visitor);
}

#endif // EXPR_TYPE_CHECK_HPP