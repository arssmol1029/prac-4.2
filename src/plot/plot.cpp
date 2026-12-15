#include "plot.hpp"

#include "sampling.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <fstream>
#include <limits>
#include <locale>
#include <stdexcept>
#include <string_view>

namespace {

struct TAxis {
    double min;
    double max;
    double firstPixel;
    double lastPixel;

    double ToPixel(double value) const {
        // Если разность границ не помещается в double, сначала уменьшаем их вдвое.
        const double scale = min < 0 && max > std::numeric_limits<double>::max() + min ? 0.5 : 1.0;
        const double t = (value * scale - min * scale) / (max * scale - min * scale);
        return std::lerp(firstPixel, lastPixel, t);
    }
};

bool ScientificLabels(double min, double max) {
    const double magnitude = std::max(std::abs(min), std::abs(max));
    return magnitude >= 1000 || magnitude < 0.01;
}

std::string TickLabel(const TAxis& axis, double t) {
    const double value = std::lerp(axis.min, axis.max, t);
    if (ScientificLabels(axis.min, axis.max)) {
        return std::format("{:.3e}", value);
    }
    return std::format("{:.3f}", std::abs(value) < 0.0005 ? 0.0 : value);
}

void DrawLine(std::ostream& out, double x1, double y1, double x2, double y2,
              std::string_view color) {
    out << std::format(R"(<line x1="{:.3f}" y1="{:.3f}" x2="{:.3f}" y2="{:.3f}" stroke="{}"/>)",
                       x1, y1, x2, y2, color) << '\n';
}

void DrawGrid(std::ostream& out, const TAxis& x, const TAxis& y) {
    constexpr int divisions = 4;
    constexpr auto gridColor = "#dce2ea";
    constexpr auto axisColor = "#64748b";

    out << R"(<g font-family="sans-serif" font-size="12" fill="#334155">)" << '\n';
    for (int i = 0; i <= divisions; ++i) {
        const double t = static_cast<double>(i) / divisions;
        const double px = std::lerp(x.firstPixel, x.lastPixel, t);
        const double py = std::lerp(y.firstPixel, y.lastPixel, t);
        DrawLine(out, px, y.firstPixel, px, y.lastPixel, gridColor);
        DrawLine(out, x.firstPixel, py, x.lastPixel, py, gridColor);

        const auto xLabel = TickLabel(x, t);
        const auto anchor = i == divisions && xLabel.size() > 5 ? "end" : "middle";
        out << std::format(R"(<text x="{:.3f}" y="{:.3f}" text-anchor="{}">{}</text>)",
                           px, y.firstPixel + 22, anchor, xLabel) << '\n';
        out << std::format(R"(<text x="{:.3f}" y="{:.3f}" text-anchor="end">{}</text>)",
                           x.firstPixel - 8, py + 4, TickLabel(y, t)) << '\n';
    }
    if (x.min <= 0 && x.max >= 0) {
        const double px = x.ToPixel(0);
        DrawLine(out, px, y.firstPixel, px, y.lastPixel, axisColor);
    }
    if (y.min <= 0 && y.max >= 0) {
        const double py = y.ToPixel(0);
        DrawLine(out, x.firstPixel, py, x.lastPixel, py, axisColor);
    }
    out << "</g>\n";
}

void DrawSegments(std::ostream& out, const functions::detail::TSample& sample,
                  const TAxis& x, const TAxis& y, std::string_view color) {
    out << std::format(R"(<g fill="none" stroke="{}" stroke-width="2" stroke-linejoin="round">)",
                       color) << '\n';
    for (const auto& segment : sample.segments) {
        if (segment.size() == 1) {
            const auto& point = segment.front();
            out << std::format(R"(<circle cx="{:.3f}" cy="{:.3f}" r="2" fill="{}" stroke="none"/>)",
                               x.ToPixel(point.x), y.ToPixel(point.y), color) << '\n';
            continue;
        }
        out << R"(<polyline points=")";
        for (std::size_t i = 0; i < segment.size(); ++i) {
            if (i > 0) {
                out << ' ';
            }
            out << std::format("{:.3f},{:.3f}", x.ToPixel(segment[i].x), y.ToPixel(segment[i].y));
        }
        out << "\"/>\n";
    }
    out << "</g>\n";
}

}

void PlotSvg(const TFunction& f, double a, double b, std::size_t count,
             const std::filesystem::path& path, const TPlotOptions& options) {
    constexpr int minLeft = 60;
    constexpr int right = 20;
    constexpr int top = 20;
    constexpr int bottom = 40;
    if (options.width <= minLeft + right || options.height <= top + bottom) {
        throw std::invalid_argument("Plot dimensions must leave room for the axes");
    }
    if (options.lineColor.empty() || options.lineColor.find_first_of("\"<&") != std::string::npos) {
        throw std::invalid_argument("Invalid SVG line color");
    }

    const auto sample = functions::detail::Sample(f, a, b, count, options.maxAbsY);
    const double left = ScientificLabels(sample.yMin, sample.yMax) ? 96 : minLeft;
    if (options.width <= left + right) {
        throw std::invalid_argument("Plot is too narrow for scientific labels");
    }

    const double width = options.width;
    const double height = options.height;
    const TAxis x{a, b, left, width - right};
    const TAxis y{sample.yMin, sample.yMax, height - bottom, top};

    std::ofstream out;
    out.imbue(std::locale::classic());
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.open(path, std::ios::binary);
    out << std::format(R"(<svg xmlns="http://www.w3.org/2000/svg" width="{:.3f}" height="{:.3f}">)",
                       width, height) << '\n';
    out << R"(<rect width="100%" height="100%" fill="white"/>)" << '\n';
    DrawGrid(out, x, y);
    DrawSegments(out, sample, x, y, options.lineColor);
    out << "</svg>\n";
    out.close();
}
