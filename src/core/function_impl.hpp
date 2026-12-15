#pragma once

#include <functional>
#include <string>

namespace functions::detail {

class TImpl {
public:
    // Лямбды могут захватывать this, поэтому адрес реализации должен быть постоянным.
    TImpl() = default;
    TImpl(const TImpl&) = delete;
    TImpl& operator=(const TImpl&) = delete;
    TImpl(TImpl&&) = delete;
    TImpl& operator=(TImpl&&) = delete;
    virtual ~TImpl() = default;

    virtual std::string ToString() const = 0;

    std::function<double(double)> value;
    std::function<double(double)> derivative;
};

}
