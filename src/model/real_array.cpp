#include "real_array.h"

#include <cmath>
#include <stdexcept>
#include <utility>

real_array::real_array(std::vector<double> values) {
    set_values(std::move(values));
}

void real_array::set_values(std::vector<double> next) {
    if (next.empty()) {
        throw std::invalid_argument("Массив не должен быть пустым.");
    }
    for (double value : next) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Элементы массива должны быть конечными числами.");
        }
    }
    values = std::move(next);
}

const std::vector<double>& real_array::get_values() const noexcept {
    return values;
}

std::size_t real_array::get_size() const noexcept {
    return values.size();
}
