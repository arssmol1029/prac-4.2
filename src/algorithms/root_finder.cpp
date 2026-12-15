#include "root_finder.hpp"

double FindRoot(const TFunction& f, double x0, double step, std::size_t iterations) {
    double x = x0;
    for (std::size_t i = 0; i < iterations; ++i) {
        x -= step * f(x) * f.GetDeriv(x);
    }
    return x;
}
