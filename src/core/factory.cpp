#include <functions/factory.hpp>

#include "../functions/constant.hpp"
#include "../functions/exp.hpp"
#include "../functions/ident.hpp"
#include "../functions/polynomial.hpp"
#include "../functions/power.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <utility>

TFunction TFunctionFactory::Create(std::string_view type, std::vector<double> params) {
    using namespace functions::detail;
    using TParams = std::vector<double>;
    using TCreator = TFunction (*)(TParams);

    static const std::unordered_map<std::string_view, TCreator> creators = {
        {"ident", [](TParams args) {
            if (!args.empty()) {
                throw std::invalid_argument("ident takes no parameters");
            }
            return TFunction(std::make_shared<TIdentImpl>());
        }},
        {"const", [](TParams args) {
            if (args.size() != 1 || !std::isfinite(args[0])) {
                throw std::invalid_argument("const requires one finite value");
            }
            return TFunction(std::make_shared<TConstantImpl>(args[0]));
        }},
        {"power", [](TParams args) {
            if (args.size() != 1 || !std::isfinite(args[0])) {
                throw std::invalid_argument("power requires one finite exponent");
            }
            return TFunction(std::make_shared<TPowerImpl>(args[0]));
        }},
        {"exp", [](TParams args) {
            if (!args.empty()) {
                throw std::invalid_argument("exp takes no parameters");
            }
            return TFunction(std::make_shared<TExpImpl>());
        }},
        {"polynomial", [](TParams args) {
            if (args.empty() || !std::ranges::all_of(args, [](double c) { return std::isfinite(c); })) {
                throw std::invalid_argument("polynomial requires a nonempty list of finite coefficients");
            }
            return TFunction(std::make_shared<TPolynomialImpl>(std::move(args)));
        }},
    };

    const auto it = creators.find(type);
    if (it == creators.end()) {
        throw std::invalid_argument(std::format("Unknown function type '{}'", type));
    }
    return it->second(std::move(params));
}

TFunction TFunctionFactory::Create(std::string_view type, double param) {
    return Create(type, std::vector<double>{param});
}

TFunction TFunctionFactory::Create(std::string_view type, std::initializer_list<double> params) {
    return Create(type, std::vector<double>(params));
}
