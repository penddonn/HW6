#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor : public ExprNodeVisitor {
  static bool isNumeric(ExprType type) {
    return type == ExprType::Integer || type == ExprType::Float;
  }

  static ExprType numericResult(ExprType left, ExprType right) {
    if (!isNumeric(left) || !isNumeric(right))
      return ExprType::ErrorType;
    if (left == ExprType::Float || right == ExprType::Float)
      return ExprType::Float;
    return ExprType::Integer;
  }

  ExprType check(const Expr &expr) {
    expr.accept(*this);
    return expr.getType();
  }

public:
  void visit(Variable &) override {}
  void visit(IntegerConstant &) override {}
  void visit(FloatConstant &) override {}
  void visit(BooleanConstant &) override {}

  void visit(UnaryArithOp &node) override {
    const auto operand = check(node.getOperand());
    node.setType(isNumeric(operand) ? operand : ExprType::ErrorType);
  }

  void visit(LogicalNotOp &node) override {
    const auto operand = check(node.getOperand());
    node.setType(operand == ExprType::Boolean ? ExprType::Boolean
                                             : ExprType::ErrorType);
  }

  void visit(BinaryArithOp &node) override {
    const auto left = check(node.getLHS());
    const auto right = check(node.getRHS());
    node.setType(numericResult(left, right));
  }

  void visit(RelationalOp &node) override {
    const auto left = check(node.getLHS());
    const auto right = check(node.getRHS());
    node.setType(isNumeric(left) && isNumeric(right) ? ExprType::Boolean
                                                    : ExprType::ErrorType);
  }

  void visit(EqualityOp &node) override {
    const auto left = check(node.getLHS());
    const auto right = check(node.getRHS());
    const bool bothBoolean =
        left == ExprType::Boolean && right == ExprType::Boolean;
    node.setType((bothBoolean || (isNumeric(left) && isNumeric(right)))
                     ? ExprType::Boolean
                     : ExprType::ErrorType);
  }

  void visit(BinaryLogicalOp &node) override {
    const auto left = check(node.getLHS());
    const auto right = check(node.getRHS());
    node.setType(left == ExprType::Boolean && right == ExprType::Boolean
                     ? ExprType::Boolean
                     : ExprType::ErrorType);
  }

  void visit(ConditionalOp &node) override {
    const auto condition = check(node.getCondition());
    const auto ifTrue = check(node.getExprTrue());
    const auto ifFalse = check(node.getExprFalse());

    auto result = ExprType::ErrorType;
    if (condition == ExprType::Boolean) {
      result = ifTrue == ExprType::Boolean && ifFalse == ExprType::Boolean
                   ? ExprType::Boolean
                   : numericResult(ifTrue, ifFalse);
    }
    node.setType(result);
  }
};

inline void typeCheck(Expr &expr) {
  TypeCheckVisitor visitor;
  expr.accept(visitor);
}

#endif
