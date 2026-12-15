#include <functions/function.hpp>

#include "function_impl.hpp"

#include <stdexcept>
#include <utility>

using functions::detail::TImpl;

namespace {

const TImpl& GetImpl(const std::shared_ptr<const TImpl>& impl) {
    if (!impl) {
        throw std::logic_error("Cannot use a moved-from TFunction");
    }
    return *impl;
}

}

TFunction::TFunction(std::shared_ptr<const TImpl> implementation)
    : impl(std::move(implementation)) {}

double TFunction::operator()(double x) const {
    return GetImpl(impl).value(x);
}

double TFunction::GetDeriv(double x) const {
    return GetImpl(impl).derivative(x);
}

std::string TFunction::ToString() const {
    return GetImpl(impl).ToString();
}
