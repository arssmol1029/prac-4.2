#include "core/factory.hpp"
#include "expressions/operators.hpp"
#include "plot/sampling.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

using functions::detail::Sample;

TEST(Plot, UniformSampling) {
    const auto square = TFunctionFactory::Create("power", 2);
    const auto sample = Sample(square, -2, 2, 5, 10);

    ASSERT_EQ(sample.segments.size(), 1u);
    const auto& points = sample.segments.front();
    ASSERT_EQ(points.size(), 5u);
    for (std::size_t i = 0; i < points.size(); ++i) {
        const double x = static_cast<double>(i) - 2;
        EXPECT_DOUBLE_EQ(points[i].x, x);
        EXPECT_DOUBLE_EQ(points[i].y, x * x);
    }
    EXPECT_DOUBLE_EQ(sample.yMin, 0);
    EXPECT_DOUBLE_EQ(sample.yMax, 4);
}

TEST(Plot, Discontinuities) {
    const auto f = TFunctionFactory::Create("const", 1) / TFunctionFactory::Create("ident");
    const auto sample = Sample(f, -1, 1, 9, 2);

    ASSERT_EQ(sample.segments.size(), 2u);
    const auto& left = sample.segments[0];
    const auto& right = sample.segments[1];
    ASSERT_EQ(left.size(), 3u);
    ASSERT_EQ(right.size(), 3u);
    EXPECT_DOUBLE_EQ(left.back().x, -0.5);
    EXPECT_DOUBLE_EQ(left.back().y, -2);
    EXPECT_DOUBLE_EQ(right.front().x, 0.5);
    EXPECT_DOUBLE_EQ(right.front().y, 2);
    EXPECT_DOUBLE_EQ(sample.yMin, -2);
    EXPECT_DOUBLE_EQ(sample.yMax, 2);
}

TEST(Plot, ConstantFunction) {
    const auto f = TFunctionFactory::Create("const", 1e20);
    const auto sample = Sample(f, -1, 1, 2, 1e20);

    EXPECT_TRUE(std::isfinite(sample.yMin));
    EXPECT_TRUE(std::isfinite(sample.yMax));
    EXPECT_LT(sample.yMin, 1e20);
    EXPECT_GT(sample.yMax, 1e20);
}

TEST(Plot, NoValidPoints) {
    const auto root = TFunctionFactory::Create("power", 0.5);
    const auto constant = TFunctionFactory::Create("const", 10);

    EXPECT_THROW(Sample(root, -5, -1, 5, 10), std::domain_error);
    EXPECT_THROW(Sample(constant, 0, 1, 5, 5), std::domain_error);
}

TEST(Plot, InvalidParameters) {
    const auto x = TFunctionFactory::Create("ident");
    const double inf = std::numeric_limits<double>::infinity();

    EXPECT_THROW(Sample(x, 0, 1, 1, 10), std::invalid_argument);
    EXPECT_THROW(Sample(x, 1, 0, 5, 10), std::invalid_argument);
    EXPECT_THROW(Sample(x, 1, 1, 5, 10), std::invalid_argument);
    EXPECT_THROW(Sample(x, 0, inf, 5, 10), std::invalid_argument);
    EXPECT_THROW(Sample(x, 0, 1, 5, -1), std::invalid_argument);
    EXPECT_THROW(Sample(x, 0, 1, 5, inf), std::invalid_argument);
}
