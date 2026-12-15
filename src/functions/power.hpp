#pragma once

#include "../core/function_impl.hpp"

#include <cmath>
#include <format>

namespace functions::detail {

class TPowerImpl final : public TImpl {
public:
    explicit TPowerImpl(double p) : exponent(p) {
        value = [this](double x) {
            return exponent == 0 ? 1.0 : std::pow(x, exponent);
        };
        derivative = [this](double x) {
            return exponent == 0 ? 0.0 : exponent * std::pow(x, exponent - 1);
        };
    }

    std::string ToString() const override {
        return std::format("x^{}", exponent);
    }

private:
    double exponent;
};

}
