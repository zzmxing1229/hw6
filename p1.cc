#ifndef EXPR_HPP
#define EXPR_HPP

#include <memory>
#include <string>
#include <utility>

class ExprNode {
public:
  ExprNode() = default;

  virtual double evaluate(double x) const = 0;

  virtual double derivative(double x) const = 0;

  virtual std::string toString() const = 0;

  virtual bool isLeaf() const { return false; }

  virtual ~ExprNode() = default;
};

class Expr {
  std::shared_ptr<ExprNode> mNode;

  Expr(std::shared_ptr<ExprNode> ptr) : mNode{std::move(ptr)} {}

public:
  Expr(double value);

  double evaluate(double x) const { return mNode->evaluate(x); }

  double derivative(double x) const { return mNode->derivative(x); }

  std::string toString() const { return mNode->toString(); }

  bool isLeaf() const { return mNode->isLeaf(); }

  static const Expr x;

  friend Expr operator+(const Expr& lhs, const Expr& rhs);
  friend Expr operator-(const Expr& lhs, const Expr& rhs);
  friend Expr operator*(const Expr& lhs, const Expr& rhs);
  friend Expr operator/(const Expr& lhs, const Expr& rhs);
  friend Expr operator+(const Expr& operand);
  friend Expr operator-(const Expr& operand);
};

static std::string wrapOperand(const Expr& e) {
  return e.isLeaf() ? e.toString() : "(" + e.toString() + ")";
}

class Variable : public ExprNode {
public:
  double evaluate(double x) const override { return x; }

  double derivative(double) const override { return 1.0; }

  std::string toString() const override { return "(x)"; }

  bool isLeaf() const override { return true; }
};

const Expr Expr::x{std::make_shared<Variable>()};

class Constant : public ExprNode {
  double mValue;

public:
  explicit Constant(double value) : mValue{value} {}

  double evaluate(double) const override { return mValue; }

  double derivative(double) const override { return 0.0; }

  std::string toString() const override { return "(" + std::to_string(mValue) + ")"; }

  bool isLeaf() const override { return true; }
};

Expr::Expr(double value) : mNode{std::make_shared<Constant>(value)} {}

enum class UnaryOpKind {
  UOK_Plus, UOK_Minus
};

class UnaryOperator : public ExprNode {
  UnaryOpKind mOpKind;
  Expr mOperand;

public:
  UnaryOperator(UnaryOpKind op, Expr operand) : mOpKind{op}, mOperand{std::move(operand)} {}

  double evaluate(double x) const override {
    double v = mOperand.evaluate(x);
    return mOpKind == UnaryOpKind::UOK_Plus ? v : -v;
  }

  double derivative(double x) const override {
    double d = mOperand.derivative(x);
    return mOpKind == UnaryOpKind::UOK_Plus ? d : -d;
  }

  std::string toString() const override {
    return (mOpKind == UnaryOpKind::UOK_Plus ? "+" : "-") + wrapOperand(mOperand);
  }
};

class BinaryOperator : public ExprNode {
protected:
  Expr mLeft;
  Expr mRight;

public:
  BinaryOperator(Expr left, Expr right)
      : mLeft{std::move(left)}, mRight{std::move(right)} {}
};

class PlusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override { return mLeft.evaluate(x) + mRight.evaluate(x); }

  double derivative(double x) const override { return mLeft.derivative(x) + mRight.derivative(x); }

  std::string toString() const override {
    return wrapOperand(mLeft) + " + " + wrapOperand(mRight);
  }
};

class MinusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override { return mLeft.evaluate(x) - mRight.evaluate(x); }

  double derivative(double x) const override { return mLeft.derivative(x) - mRight.derivative(x); }

  std::string toString() const override {
    return wrapOperand(mLeft) + " - " + wrapOperand(mRight);
  }
};

class MultiplyOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override { return mLeft.evaluate(x) * mRight.evaluate(x); }

  double derivative(double x) const override {
    return mLeft.derivative(x) * mRight.evaluate(x) + mLeft.evaluate(x) * mRight.derivative(x);
  }

  std::string toString() const override {
    return wrapOperand(mLeft) + " * " + wrapOperand(mRight);
  }
};

class DivideOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override { return mLeft.evaluate(x) / mRight.evaluate(x); }

  double derivative(double x) const override {
    double l = mLeft.evaluate(x);
    double r = mRight.evaluate(x);
    double dl = mLeft.derivative(x);
    double dr = mRight.derivative(x);
    return (dl * r - l * dr) / (r * r);
  }

  std::string toString() const override {
    return wrapOperand(mLeft) + " / " + wrapOperand(mRight);
  }
};

Expr operator+(const Expr& lhs, const Expr& rhs) {
  return Expr(std::make_shared<PlusOp>(lhs, rhs));
}

Expr operator-(const Expr& lhs, const Expr& rhs) {
  return Expr(std::make_shared<MinusOp>(lhs, rhs));
}

Expr operator*(const Expr& lhs, const Expr& rhs) {
  return Expr(std::make_shared<MultiplyOp>(lhs, rhs));
}

Expr operator/(const Expr& lhs, const Expr& rhs) {
  return Expr(std::make_shared<DivideOp>(lhs, rhs));
}

Expr operator+(const Expr& operand) {
  return Expr(std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Plus, operand));
}

Expr operator-(const Expr& operand) {
  return Expr(std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Minus, operand));
}

#endif // EXPR_HPP