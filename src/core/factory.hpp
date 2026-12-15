#pragma once

#include "function.hpp"

#include <initializer_list>
#include <string_view>
#include <vector>

class TFunctionFactory {
public:
    static TFunction Create(std::string_view type, std::vector<double> params = {});
    static TFunction Create(std::string_view type, double param);
    static TFunction Create(std::string_view type, std::initializer_list<double> params);
};
