#pragma once

#include "../core/function.hpp"

#include <cstddef>

double FindRoot(const TFunction& f, double x0, double step, std::size_t iterations);
