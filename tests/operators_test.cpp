#include <functions/factory.hpp>
#include <functions/operators.hpp>

#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>

TEST(Operators, SumKeepsOriginalOperands) {
    auto f = TFunctionFactory::Create("power", 2);
    const auto sum = f + TFunctionFactory::Create("polynomial", {7, 0, 3, 15});
    f = TFunctionFactory::Create("ident");

    EXPECT_DOUBLE_EQ(sum(2), 143);
    EXPECT_DOUBLE_EQ(sum.GetDeriv(1), 53);
}

TEST(Operators, NestedExpression) {
    const auto x = TFunctionFactory::Create("ident");
    const auto square = TFunctionFactory::Create("power", 2);
    const auto one = TFunctionFactory::Create("const", 1);
    const auto f = (x * square - (x + one)) / x;

    EXPECT_EQ(f.ToString(), "(((x * x^2) - (x + 1)) / x)");
    EXPECT_DOUBLE_EQ(f(2), 2.5);
    EXPECT_DOUBLE_EQ(f.GetDeriv(2), 4.25);
    EXPECT_TRUE(std::isnan(f(0)));
    EXPECT_TRUE(std::isnan(f.GetDeriv(0)));
}

TEST(Operators, RejectUnsupportedOperands) {
    const auto f = TFunctionFactory::Create("ident");

    EXPECT_THROW(f + "abc", std::logic_error);
    EXPECT_THROW("abc" + f, std::logic_error);
    EXPECT_THROW(1 - f, std::logic_error);
    EXPECT_THROW(f * 2.0, std::logic_error);
    EXPECT_THROW(3 / f, std::logic_error);
}
