#pragma once

#include <memory>
#include <string>

namespace functions::detail {
class TImpl;
}

class TFunction {
public:
    double operator()(double x) const;
    double GetDeriv(double x) const;
    std::string ToString() const;

private:
    explicit TFunction(std::shared_ptr<const functions::detail::TImpl> impl);

    std::shared_ptr<const functions::detail::TImpl> impl;

    friend class TFunctionFactory;
    friend TFunction operator+(const TFunction& lhs, const TFunction& rhs);
    friend TFunction operator-(const TFunction& lhs, const TFunction& rhs);
    friend TFunction operator*(const TFunction& lhs, const TFunction& rhs);
    friend TFunction operator/(const TFunction& lhs, const TFunction& rhs);
};
