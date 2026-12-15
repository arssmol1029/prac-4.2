#pragma once

#include "../core/function_impl.hpp"

#include <cmath>
#include <cstddef>
#include <format>
#include <utility>
#include <vector>

namespace functions::detail {

class TPolynomialImpl final : public TImpl {
public:
    explicit TPolynomialImpl(std::vector<double> params) : coefficients(std::move(params)) {
        value = [this](double x) {
            double result = 0;
            for (std::size_t i = coefficients.size(); i > 0; --i) {
                result = result * x + coefficients[i - 1];
            }
            return result;
        };
        derivative = [this](double x) {
            double result = 0;
            for (std::size_t i = coefficients.size(); i > 1; --i) {
                result = result * x + static_cast<double>(i - 1) * coefficients[i - 1];
            }
            return result;
        };
    }

    std::string ToString() const override {
        std::string result;
        bool needsParentheses = false;
        for (std::size_t i = 0; i < coefficients.size(); ++i) {
            const double c = coefficients[i];
            if (c == 0) {
                continue;
            }
            if (!result.empty()) {
                needsParentheses = true;
                result += c < 0 ? " - " : " + ";
            } else if (c < 0) {
                result += '-';
            }
            if (i == 0) {
                result += std::format("{}", std::abs(c));
                continue;
            }
            if (std::abs(c) != 1) {
                needsParentheses = true;
                result += std::format("{}*", std::abs(c));
            }
            result += 'x';
            if (i > 1) {
                result += std::format("^{}", i);
            }
        }
        if (result.empty()) {
            return "0";
        }
        return needsParentheses ? std::format("({})", result) : result;
    }

private:
    std::vector<double> coefficients;
};

}
