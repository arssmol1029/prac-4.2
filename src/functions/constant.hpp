#pragma once

#include "../core/function_impl.hpp"

#include <format>

namespace functions::detail {

class TConstantImpl final : public TImpl {
public:
    explicit TConstantImpl(double c) : constant(c) {
        value = [this](double) { return constant; };
        derivative = [](double) { return 0.0; };
    }

    std::string ToString() const override {
        return std::format("{}", constant);
    }

private:
    double constant;
};

}
