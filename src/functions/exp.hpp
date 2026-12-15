#pragma once

#include "../core/function_impl.hpp"

#include <cmath>

namespace functions::detail {

class TExpImpl final : public TImpl {
public:
    TExpImpl() {
        value = [](double x) { return std::exp(x); };
        derivative = value;
    }

    std::string ToString() const override {
        return "exp(x)";
    }
};

}
