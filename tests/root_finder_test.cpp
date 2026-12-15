#include "algorithms/root_finder.hpp"
#include "core/factory.hpp"
#include "expressions/operators.hpp"

#include <gtest/gtest.h>

TEST(RootFinder, ZeroIterations) {
    const auto f = TFunctionFactory::Create("ident");

    EXPECT_DOUBLE_EQ(FindRoot(f, 5.0, 0.1, 0), 5.0);
}

TEST(RootFinder, FixedIterationCount) {
    const auto square = TFunctionFactory::Create("power", 2);
    const auto four = TFunctionFactory::Create("const", 4);
    const auto f = square - four;

    EXPECT_DOUBLE_EQ(FindRoot(f, 1.0, 0.0625, 1), 1.375);
    EXPECT_DOUBLE_EQ(FindRoot(f, 1.0, 0.0625, 2), 1.737548828125);
}

TEST(RootFinder, FindsRootOfExpression) {
    const auto square = TFunctionFactory::Create("power", 2);
    const auto four = TFunctionFactory::Create("const", 4);
    const auto f = square - four;

    EXPECT_NEAR(FindRoot(f, 1.0, 0.0625, 10), 2.0, 1e-9);
    EXPECT_NEAR(FindRoot(f, -1.0, 0.0625, 10), -2.0, 1e-9);
}
