#pragma once

#include "../core/function_impl.hpp"

namespace functions::detail {

class TIdentImpl final : public TImpl {
public:
    TIdentImpl() {
        value = [](double x) { return x; };
        derivative = [](double) { return 1.0; };
    }

    std::string ToString() const override {
        return "x";
    }
};

}
