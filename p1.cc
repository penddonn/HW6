#ifndef CS100_HW6_P1_CC
#define CS100_HW6_P1_CC

#include <memory>
#include <string>
#include <utility>

namespace expression_detail {
class ExprNode {
public:
  virtual double evaluate(double x) const = 0;
  virtual double derivative(double x) const = 0;
  virtual std::string toString() const = 0;
  virtual ~ExprNode() = default;
};
} // namespace expression_detail

class Expr {
  std::shared_ptr<expression_detail::ExprNode> mNode;

  explicit Expr(std::shared_ptr<expression_detail::ExprNode> node)
      : mNode{std::move(node)} {}

public:
  Expr(double value);
  static const Expr x;

  double evaluate(double value) const { return mNode->evaluate(value); }
  double derivative(double value) const { return mNode->derivative(value); }
  std::string toString() const { return mNode->toString(); }

  friend Expr operator+(const Expr &operand);
  friend Expr operator-(const Expr &operand);
  friend Expr operator+(const Expr &left, const Expr &right);
  friend Expr operator-(const Expr &left, const Expr &right);
  friend Expr operator*(const Expr &left, const Expr &right);
  friend Expr operator/(const Expr &left, const Expr &right);
};

namespace expression_detail {
class Constant : public ExprNode {
  double mValue;

public:
  explicit Constant(double value) : mValue{value} {}

  double evaluate(double) const override { return mValue; }
  double derivative(double) const override { return 0.0; }
  std::string toString() const override { return std::to_string(mValue); }
};

class Variable : public ExprNode {
public:
  double evaluate(double x) const override { return x; }
  double derivative(double) const override { return 1.0; }
  std::string toString() const override { return "x"; }
};

class UnaryOperator : public ExprNode {
  char mOperator;
  Expr mOperand;

public:
  UnaryOperator(char op, const Expr &operand)
      : mOperator{op}, mOperand{operand} {}

  double evaluate(double x) const override {
    const double value = mOperand.evaluate(x);
    return mOperator == '-' ? -value : value;
  }

  double derivative(double x) const override {
    const double slope = mOperand.derivative(x);
    return mOperator == '-' ? -slope : slope;
  }

  std::string toString() const override {
    return mOperator + ("(" + mOperand.toString() + ")");
  }
};

class BinaryOperator : public ExprNode {
  char mOperator;

protected:
  Expr mLeft;
  Expr mRight;

public:
  BinaryOperator(char op, const Expr &left, const Expr &right)
      : mOperator{op}, mLeft{left}, mRight{right} {}

  std::string toString() const override {
    return "(" + mLeft.toString() + ") " + mOperator + " (" +
           mRight.toString() + ")";
  }
};

class PlusOperator : public BinaryOperator {
public:
  PlusOperator(const Expr &left, const Expr &right)
      : BinaryOperator{'+', left, right} {}

  double evaluate(double x) const override {
    return mLeft.evaluate(x) + mRight.evaluate(x);
  }
  double derivative(double x) const override {
    return mLeft.derivative(x) + mRight.derivative(x);
  }
};

class MinusOperator : public BinaryOperator {
public:
  MinusOperator(const Expr &left, const Expr &right)
      : BinaryOperator{'-', left, right} {}

  double evaluate(double x) const override {
    return mLeft.evaluate(x) - mRight.evaluate(x);
  }
  double derivative(double x) const override {
    return mLeft.derivative(x) - mRight.derivative(x);
  }
};

class MultiplyOperator : public BinaryOperator {
public:
  MultiplyOperator(const Expr &left, const Expr &right)
      : BinaryOperator{'*', left, right} {}

  double evaluate(double x) const override {
    return mLeft.evaluate(x) * mRight.evaluate(x);
  }
  double derivative(double x) const override {
    return mLeft.derivative(x) * mRight.evaluate(x) +
           mLeft.evaluate(x) * mRight.derivative(x);
  }
};

class DivideOperator : public BinaryOperator {
public:
  DivideOperator(const Expr &left, const Expr &right)
      : BinaryOperator{'/', left, right} {}

  double evaluate(double x) const override {
    return mLeft.evaluate(x) / mRight.evaluate(x);
  }
  double derivative(double x) const override {
    const double denominator = mRight.evaluate(x);
    return (mLeft.derivative(x) * denominator -
            mLeft.evaluate(x) * mRight.derivative(x)) /
           (denominator * denominator);
  }
};
} // namespace expression_detail

inline Expr::Expr(double value)
    : mNode{std::make_shared<expression_detail::Constant>(value)} {}

inline const Expr Expr::x{std::make_shared<expression_detail::Variable>()};

inline Expr operator+(const Expr &operand) {
  return Expr{std::make_shared<expression_detail::UnaryOperator>('+', operand)};
}

inline Expr operator-(const Expr &operand) {
  return Expr{std::make_shared<expression_detail::UnaryOperator>('-', operand)};
}

inline Expr operator+(const Expr &left, const Expr &right) {
  return Expr{std::make_shared<expression_detail::PlusOperator>(left, right)};
}

inline Expr operator-(const Expr &left, const Expr &right) {
  return Expr{std::make_shared<expression_detail::MinusOperator>(left, right)};
}

inline Expr operator*(const Expr &left, const Expr &right) {
  return Expr{std::make_shared<expression_detail::MultiplyOperator>(left, right)};
}

inline Expr operator/(const Expr &left, const Expr &right) {
  return Expr{std::make_shared<expression_detail::DivideOperator>(left, right)};
}

#endif
