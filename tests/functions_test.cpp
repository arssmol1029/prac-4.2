#include <functions/factory.hpp>

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

TEST(Functions, Identity) {
    const auto f = TFunctionFactory::Create("ident");
    EXPECT_DOUBLE_EQ(f(-2.5), -2.5);
    EXPECT_DOUBLE_EQ(f.GetDeriv(-2.5), 1);
    EXPECT_EQ(f.ToString(), "x");
}

TEST(Functions, Constant) {
    const auto f = TFunctionFactory::Create("const", -3.5);
    EXPECT_DOUBLE_EQ(f(10), -3.5);
    EXPECT_DOUBLE_EQ(f.GetDeriv(10), 0);
    EXPECT_EQ(f.ToString(), "-3.5");
}

TEST(Functions, Power) {
    const auto f = TFunctionFactory::Create("power", 2);
    EXPECT_DOUBLE_EQ(f(-3), 9);
    EXPECT_DOUBLE_EQ(f.GetDeriv(3), 6);
    EXPECT_EQ(f.ToString(), "x^2");
}

TEST(Functions, ZeroExponentAtOrigin) {
    const auto f = TFunctionFactory::Create("power", 0);
    EXPECT_DOUBLE_EQ(f(0), 1);
    EXPECT_DOUBLE_EQ(f.GetDeriv(0), 0);
}

TEST(Functions, Exponential) {
    const auto f = TFunctionFactory::Create("exp");
    EXPECT_DOUBLE_EQ(f(1), std::exp(1.0));
    EXPECT_DOUBLE_EQ(f.GetDeriv(1), std::exp(1.0));
    EXPECT_EQ(f.ToString(), "exp(x)");
}

TEST(Functions, PolynomialUsesAscendingPowers) {
    const auto f = TFunctionFactory::Create("polynomial", {7, 0, 3, 15});
    EXPECT_DOUBLE_EQ(f(10), 15307);
    EXPECT_DOUBLE_EQ(f.GetDeriv(1), 51);
    EXPECT_EQ(f.ToString(), "(7 + 3*x^2 + 15*x^3)");
}

TEST(Functions, ZeroPolynomial) {
    const auto f = TFunctionFactory::Create("polynomial", {0});
    EXPECT_DOUBLE_EQ(f(2), 0);
    EXPECT_DOUBLE_EQ(f.GetDeriv(2), 0);
    EXPECT_EQ(f.ToString(), "0");
}

TEST(Functions, PolynomialOwnsCoefficients) {
    std::vector<double> coefficients{0, -1, 1};
    const auto f = TFunctionFactory::Create("polynomial", coefficients);
    coefficients[1] = 5;
    EXPECT_DOUBLE_EQ(f(3), 6);
    EXPECT_EQ(f.ToString(), "(-x + x^2)");
}

TEST(Functions, ReassigningOriginalPreservesCopy) {
    auto f = TFunctionFactory::Create("power", 3);
    const auto copy = f;
    f = TFunctionFactory::Create("ident");
    EXPECT_DOUBLE_EQ(f(2), 2);
    EXPECT_DOUBLE_EQ(copy(2), 8);
    EXPECT_DOUBLE_EQ(copy.GetDeriv(2), 12);
}

TEST(Functions, MovedFromFunctionCanBeReassigned) {
    auto f = TFunctionFactory::Create("const", 5);
    const auto moved = std::move(f);
    EXPECT_DOUBLE_EQ(moved(0), 5);
    EXPECT_THROW(f(0), std::logic_error);
    f = moved;
    EXPECT_DOUBLE_EQ(f(0), 5);
}

TEST(Factory, RejectsUnknownType) {
    EXPECT_THROW(TFunctionFactory::Create("unknown"), std::invalid_argument);
}

TEST(Factory, RejectsWrongParameterCount) {
    EXPECT_THROW(TFunctionFactory::Create("ident", 1), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("exp", {1, 2}), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("const"), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("power", {}), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("power", {2, 3}), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("polynomial", {}), std::invalid_argument);
}

TEST(Factory, RejectsNonFiniteParameters) {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW(TFunctionFactory::Create("const", inf), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("power", nan), std::invalid_argument);
    EXPECT_THROW(TFunctionFactory::Create("polynomial", {0, 1, -inf}), std::invalid_argument);
}
