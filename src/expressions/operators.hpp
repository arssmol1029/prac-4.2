#pragma once

#include "../core/function.hpp"

#include <concepts>
#include <stdexcept>
#include <type_traits>

TFunction operator+(const TFunction& lhs, const TFunction& rhs);
TFunction operator-(const TFunction& lhs, const TFunction& rhs);
TFunction operator*(const TFunction& lhs, const TFunction& rhs);
TFunction operator/(const TFunction& lhs, const TFunction& rhs);

namespace functions::detail {

template <class L, class R>
concept UnsupportedOperands =
    std::same_as<std::remove_cvref_t<L>, TFunction> !=
    std::same_as<std::remove_cvref_t<R>, TFunction>;

}

template <class L, class R>
    requires functions::detail::UnsupportedOperands<L, R>
TFunction operator+(const L&, const R&) {
    throw std::logic_error("operator+ requires two TFunction operands");
}

template <class L, class R>
    requires functions::detail::UnsupportedOperands<L, R>
TFunction operator-(const L&, const R&) {
    throw std::logic_error("operator- requires two TFunction operands");
}

template <class L, class R>
    requires functions::detail::UnsupportedOperands<L, R>
TFunction operator*(const L&, const R&) {
    throw std::logic_error("operator* requires two TFunction operands");
}

template <class L, class R>
    requires functions::detail::UnsupportedOperands<L, R>
TFunction operator/(const L&, const R&) {
    throw std::logic_error("operator/ requires two TFunction operands");
}
