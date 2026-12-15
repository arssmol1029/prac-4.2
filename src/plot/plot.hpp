#pragma once

#include "../core/function.hpp"

#include <cstddef>
#include <filesystem>
#include <limits>
#include <string>

struct TPlotOptions {
    int width = 800;
    int height = 600;
    std::string lineColor = "blue";
    double maxAbsY = std::numeric_limits<double>::max();
};

void PlotSvg(const TFunction& f, double a, double b, std::size_t count,
             const std::filesystem::path& path, const TPlotOptions& options = {});
