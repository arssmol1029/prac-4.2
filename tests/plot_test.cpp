#include "core/factory.hpp"
#include "expressions/operators.hpp"
#include "plot/plot.hpp"
#include "plot/sampling.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>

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
    EXPECT_THROW(PlotSvg(x, 0, 1, 5, {}, {.width = 80}), std::invalid_argument);
    EXPECT_THROW(PlotSvg(x, 0, 1, 5, {}, {.height = 60}), std::invalid_argument);
}

namespace {

std::string Render(const std::string& name, const TFunction& f, std::size_t count,
                   const TPlotOptions& options = {}) {
    const auto path = std::filesystem::temp_directory_path() /
                      ("prac42-" + std::to_string(std::random_device{}()) + "-" + name);
    PlotSvg(f, -1, 1, count, path, options);
    std::ifstream input(path, std::ios::binary);
    const std::string svg{std::istreambuf_iterator<char>(input), {}};
    input.close();
    std::filesystem::remove(path);
    return svg;
}

}

TEST(Plot, SvgRendering) {
    const auto f = TFunctionFactory::Create("const", 1) / TFunctionFactory::Create("ident");
    const TPlotOptions options{.width = 480, .height = 300, .lineColor = "red", .maxAbsY = 2};
    const auto svg = Render("hyperbola.svg", f, 9, options);

    EXPECT_TRUE(svg.starts_with("<svg "));
    EXPECT_TRUE(svg.ends_with("</svg>\n"));
    EXPECT_NE(svg.find(R"(width="480.000" height="300.000")"), std::string::npos);
    EXPECT_NE(svg.find(R"(stroke="red")"), std::string::npos);
    EXPECT_EQ(svg.find("nan"), std::string::npos);
    EXPECT_EQ(svg.find("inf"), std::string::npos);

    const auto left = svg.find("<polyline ");
    ASSERT_NE(left, std::string::npos);
    const auto right = svg.find("<polyline ", left + 1);
    ASSERT_NE(right, std::string::npos);
    EXPECT_EQ(svg.find("<polyline ", right + 1), std::string::npos);
    EXPECT_EQ(svg.find(R"(<polyline points="60.000,200.000 110.000,220.000 160.000,260.000")"), left);
    EXPECT_EQ(svg.find(R"(<polyline points="360.000,20.000 410.000,60.000 460.000,80.000")"), right);

    const auto dots = Render("points.svg", f, 3, options);
    EXPECT_EQ(dots.find("<polyline "), std::string::npos);
    EXPECT_NE(dots.find(R"(<circle cx="60.000" cy="260.000")"), std::string::npos);
    EXPECT_NE(dots.find(R"(<circle cx="460.000" cy="20.000")"), std::string::npos);
}

TEST(Plot, DeterministicOutput) {
    const auto square = TFunctionFactory::Create("power", 2);
    const auto first = Render("first.svg", square, 100);
    const auto second = Render("second.svg", square, 100);

    ASSERT_FALSE(first.empty());
    EXPECT_EQ(first, second);
}
