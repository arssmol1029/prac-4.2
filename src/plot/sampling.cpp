#include "sampling.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace functions::detail {

TSample Sample(const TFunction& f, double a, double b, std::size_t count, double maxAbsY) {
    if (count < 2) {
        throw std::invalid_argument("At least two sample points are required");
    }
    if (!std::isfinite(a) || !std::isfinite(b) || a >= b) {
        throw std::invalid_argument("Expected finite bounds with a < b");
    }
    if (!std::isfinite(maxAbsY) || maxAbsY < 0) {
        throw std::invalid_argument("maxAbsY must be finite and nonnegative");
    }

    constexpr double limit = std::numeric_limits<double>::max();
    TSample sample{{}, limit, -limit};
    bool startSegment = true;
    for (std::size_t i = 0; i < count; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(count - 1);
        const double x = std::lerp(a, b, t);
        const double y = f(x);
        if (!std::isfinite(y) || std::abs(y) > maxAbsY) {
            startSegment = true;
            continue;
        }

        if (startSegment) {
            sample.segments.emplace_back();
            startSegment = false;
        }
        sample.segments.back().push_back({x, y});
        sample.yMin = std::min(sample.yMin, y);
        sample.yMax = std::max(sample.yMax, y);
    }

    if (sample.segments.empty()) {
        throw std::domain_error("No valid points to plot");
    }
    if (sample.yMin == sample.yMax) {
        const double y = sample.yMin;
        const double delta = std::max(1.0, std::abs(y) * 0.01);
        sample.yMin = y <= -limit + delta ? -limit : y - delta;
        sample.yMax = y >= limit - delta ? limit : y + delta;
    }
    return sample;
}

}
