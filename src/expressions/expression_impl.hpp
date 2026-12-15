#pragma once

#include "../core/function_impl.hpp"

#include <functions/function.hpp>

#include <format>
#include <limits>
#include <stdexcept>

namespace functions::detail {

class TExpressionImpl final : public TImpl {
public:
    TExpressionImpl(const TFunction& left, const TFunction& right, char op)
        : lhs(left), rhs(right), operation(op) {
        switch (operation) {
            case '+':
                value = [this](double x) { return lhs(x) + rhs(x); };
                derivative = [this](double x) { return lhs.GetDeriv(x) + rhs.GetDeriv(x); };
                break;
            case '-':
                value = [this](double x) { return lhs(x) - rhs(x); };
                derivative = [this](double x) { return lhs.GetDeriv(x) - rhs.GetDeriv(x); };
                break;
            case '*':
                value = [this](double x) { return lhs(x) * rhs(x); };
                derivative = [this](double x) {
                    return lhs.GetDeriv(x) * rhs(x) + lhs(x) * rhs.GetDeriv(x);
                };
                break;
            case '/':
                value = [this](double x) {
                    const double divisor = rhs(x);
                    if (divisor == 0) {
                        return std::numeric_limits<double>::quiet_NaN();
                    }
                    return lhs(x) / divisor;
                };
                derivative = [this](double x) {
                    const double divisor = rhs(x);
                    if (divisor == 0) {
                        return std::numeric_limits<double>::quiet_NaN();
                    }
                    return (lhs.GetDeriv(x) - lhs(x) / divisor * rhs.GetDeriv(x)) / divisor;
                };
                break;
            default:
                throw std::invalid_argument("Unknown arithmetic operator");
        }
    }

    std::string ToString() const override {
        return std::format("({} {} {})", lhs.ToString(), operation, rhs.ToString());
    }

private:
    TFunction lhs;
    TFunction rhs;
    char operation;
};

}
