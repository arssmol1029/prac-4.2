// c++ -std=c++20 -Isrc main.cpp src/*/*.cpp -o manual
#include "algorithms/root_finder.hpp"
#include "core/factory.hpp"
#include "core/function.hpp"
#include "expressions/operators.hpp"
#include "plot/plot.hpp"

#include <exception>
#include <filesystem>
#include <format>
#include <iostream>

void PrintFunction(const TFunction& f, double x) {
    std::cout << std::format("{:<34} f({}) = {:<14.8g} f'({}) = {:.8g}\n",
                             f.ToString(), x, f(x), x, f.GetDeriv(x));
}

int main() {
    try {
        const auto x = TFunctionFactory::Create("ident");
        const auto one = TFunctionFactory::Create("const", 1);
        const auto square = TFunctionFactory::Create("power", 2);
        const auto exponential = TFunctionFactory::Create("exp");
        const auto polynomial = TFunctionFactory::Create("polynomial", {7, 0, 3, 15});

        const auto parabola = square - TFunctionFactory::Create("const", 4);
        const auto hyperbola = one / x;

        const double point = 1.0;
        for (const auto& f : {x, one, square, exponential, polynomial,
                              square + polynomial, x * exponential, parabola, hyperbola}) {
            PrintFunction(f, point);
        }

        for (double start : {-1.0, 1.0}) {
            const double root = FindRoot(parabola, start, 0.0625, 10);
            std::cout << std::format("{} = 0, x0 = {}, x = {}, f(x) = {}\n",
                                     parabola.ToString(), start, root, parabola(root));
        }

        const std::filesystem::path plots = "plots";
        std::filesystem::create_directories(plots);
        PlotSvg(parabola, -3, 3, 601, plots / "parabola.svg");
        PlotSvg(hyperbola, -2, 2, 401, plots / "hyperbola.svg",
                {.lineColor = "red", .maxAbsY = 5});
        std::cout << "Графики сохранены в " << std::filesystem::absolute(plots) << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
