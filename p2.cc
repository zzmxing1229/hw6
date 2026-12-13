#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor : public ExprNodeVisitor {
  static bool isNumeric(ExprType t) {
    return t == ExprType::Integer || t == ExprType::Float;
  }

  static ExprType commonType(ExprType a, ExprType b) {
    if (a == b)
      return a;
    if (isNumeric(a) && isNumeric(b))
      return ExprType::Float;
    return ExprType::ErrorType;
  }

public:
  void visit(Variable &) override {}
  void visit(IntegerConstant &) override {}
  void visit(FloatConstant &) override {}
  void visit(BooleanConstant &) override {}

  void visit(UnaryArithOp &node) override {
    node.getOperand().accept(*this);
    ExprType t = node.getOperand().getType();
    node.setType(isNumeric(t) ? t : ExprType::ErrorType);
  }

  void visit(LogicalNotOp &node) override {
    node.getOperand().accept(*this);
    node.setType(node.getOperand().getType() == ExprType::Boolean
                     ? ExprType::Boolean
                     : ExprType::ErrorType);
  }

  void visit(BinaryArithOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType l = node.getLHS().getType();
    ExprType r = node.getRHS().getType();
    if (!isNumeric(l) || !isNumeric(r))
      node.setType(ExprType::ErrorType);
    else if (node.getOpKind() == OperatorKind::BinaryDivide)
      node.setType(ExprType::Float);
    else
      node.setType(commonType(l, r));
  }

  void visit(EqualityOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    node.setType(commonType(node.getLHS().getType(),
                            node.getRHS().getType()) == ExprType::ErrorType
                     ? ExprType::ErrorType
                     : ExprType::Boolean);
  }

  void visit(RelationalOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    node.setType(isNumeric(node.getLHS().getType()) &&
                         isNumeric(node.getRHS().getType())
                     ? ExprType::Boolean
                     : ExprType::ErrorType);
  }

  void visit(BinaryLogicalOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    node.setType(node.getLHS().getType() == ExprType::Boolean &&
                         node.getRHS().getType() == ExprType::Boolean
                     ? ExprType::Boolean
                     : ExprType::ErrorType);
  }

  void visit(ConditionalOp &node) override {
    node.getCondition().accept(*this);
    node.getExprTrue().accept(*this);
    node.getExprFalse().accept(*this);
    if (node.getCondition().getType() != ExprType::Boolean) {
      node.setType(ExprType::ErrorType);
      return;
    }
    node.setType(commonType(node.getExprTrue().getType(),
                            node.getExprFalse().getType()));
  }
};

void typeCheck(Expr &expr) {
  TypeCheckVisitor visitor;
  expr.accept(visitor);
}

#endif // EXPR_TYPE_CHECK_HPP