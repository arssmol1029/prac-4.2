#include <functions/operators.hpp>

#include "expression_impl.hpp"

#include <memory>

using functions::detail::TExpressionImpl;

TFunction operator+(const TFunction& lhs, const TFunction& rhs) {
    return TFunction(std::make_shared<TExpressionImpl>(lhs, rhs, '+'));
}

TFunction operator-(const TFunction& lhs, const TFunction& rhs) {
    return TFunction(std::make_shared<TExpressionImpl>(lhs, rhs, '-'));
}

TFunction operator*(const TFunction& lhs, const TFunction& rhs) {
    return TFunction(std::make_shared<TExpressionImpl>(lhs, rhs, '*'));
}

TFunction operator/(const TFunction& lhs, const TFunction& rhs) {
    return TFunction(std::make_shared<TExpressionImpl>(lhs, rhs, '/'));
}
