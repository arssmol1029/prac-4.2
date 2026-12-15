#pragma once

#include <functions/function.hpp>

#include <cstddef>
#include <vector>

namespace functions::detail {

struct TPoint {
    double x;
    double y;
};

struct TSample {
    std::vector<std::vector<TPoint>> segments;
    double yMin;
    double yMax;
};

TSample Sample(const TFunction& f, double a, double b, std::size_t count, double maxAbsY);

}
