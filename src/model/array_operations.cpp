#include "array_operations.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace {
void require_values(const std::vector<double>& values) {
    if (values.empty()) {
        throw std::invalid_argument("Массив не должен быть пустым.");
    }
    for (double value : values) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Элементы массива должны быть конечными числами.");
        }
    }
}

void require_range(double a, double b) {
    if (!std::isfinite(a) || !std::isfinite(b) || a > b) {
        throw std::invalid_argument("Границы интервала должны быть конечными числами и a <= b.");
    }
}

std::size_t max_index(const std::vector<double>& values) {
    return static_cast<std::size_t>(std::max_element(values.begin(), values.end()) - values.begin());
}

std::size_t min_index(const std::vector<double>& values) {
    return static_cast<std::size_t>(std::min_element(values.begin(), values.end()) - values.begin());
}

std::size_t first_with_sign(const std::vector<double>& values, bool negative) {
    const auto found = std::find_if(values.begin(), values.end(), [negative](double value) {
        return negative ? value < 0 : value > 0;
    });
    if (found == values.end()) {
        throw std::domain_error(negative ? "В массиве нет отрицательных элементов." : "В массиве нет положительных элементов.");
    }
    return static_cast<std::size_t>(found - values.begin());
}

double sum_after(const std::vector<double>& values, std::size_t index) {
    return std::accumulate(values.begin() + static_cast<std::ptrdiff_t>(index + 1), values.end(), 0.0);
}
}

std::size_t standard_array_operations::max_abs_index(const std::vector<double>& values) const {
    require_values(values);
    const auto found = std::max_element(values.begin(), values.end(), [](double lhs, double rhs) {
        return std::abs(lhs) < std::abs(rhs);
    });
    return static_cast<std::size_t>(found - values.begin());
}

std::size_t standard_array_operations::min_abs_index(const std::vector<double>& values) const {
    require_values(values);
    const auto found = std::min_element(values.begin(), values.end(), [](double lhs, double rhs) {
        return std::abs(lhs) < std::abs(rhs);
    });
    return static_cast<std::size_t>(found - values.begin());
}

double standard_array_operations::sum_abs_after_first_negative(const std::vector<double>& values) const {
    require_values(values);
    const auto index = first_with_sign(values, true);
    return std::accumulate(values.begin() + static_cast<std::ptrdiff_t>(index + 1), values.end(), 0.0,
        [](double result, double value) { return result + std::abs(value); });
}

std::vector<double> standard_array_operations::compress(const std::vector<double>& values, double a, double b) const {
    require_values(values);
    require_range(a, b);
    std::vector<double> result;
    result.reserve(values.size());
    for (double value : values) {
        if (value < a || value > b) {
            result.push_back(value);
        }
    }
    result.resize(values.size(), 0.0);
    return result;
}

double standard_array_operations::sum_after_first_positive(const std::vector<double>& values) const {
    require_values(values);
    return sum_after(values, first_with_sign(values, false));
}

std::vector<double> standard_array_operations::partition_by_integer_part(const std::vector<double>& values, double a, double b) const {
    require_values(values);
    require_range(a, b);
    std::vector<double> result = values;
    std::stable_partition(result.begin(), result.end(), [a, b](double value) {
        const double integer_part = std::trunc(value);
        return integer_part >= a && integer_part <= b;
    });
    return result;
}

std::size_t standard_array_operations::count_in_range(const std::vector<double>& values, double a, double b) const {
    require_values(values);
    require_range(a, b);
    return static_cast<std::size_t>(std::count_if(values.begin(), values.end(), [a, b](double value) {
        return value >= a && value <= b;
    }));
}

double standard_array_operations::sum_after_max(const std::vector<double>& values) const {
    require_values(values);
    return sum_after(values, max_index(values));
}

std::vector<double> standard_array_operations::sort_by_abs_desc(const std::vector<double>& values) const {
    require_values(values);
    auto result = values;
    std::stable_sort(result.begin(), result.end(), [](double lhs, double rhs) {
        return std::abs(lhs) > std::abs(rhs);
    });
    return result;
}

std::size_t standard_array_operations::count_zero(const std::vector<double>& values) const {
    require_values(values);
    return static_cast<std::size_t>(std::count(values.begin(), values.end(), 0.0));
}

double standard_array_operations::sum_after_min(const std::vector<double>& values) const {
    require_values(values);
    return sum_after(values, min_index(values));
}

std::vector<double> standard_array_operations::sort_by_abs_asc(const std::vector<double>& values) const {
    require_values(values);
    auto result = values;
    std::stable_sort(result.begin(), result.end(), [](double lhs, double rhs) {
        return std::abs(lhs) < std::abs(rhs);
    });
    return result;
}

std::size_t standard_array_operations::count_greater(const std::vector<double>& values, double limit) const {
    require_values(values);
    if (!std::isfinite(limit)) {
        throw std::invalid_argument("Порог должен быть конечным числом.");
    }
    return static_cast<std::size_t>(std::count_if(values.begin(), values.end(), [limit](double value) {
        return value > limit;
    }));
}

double standard_array_operations::product_after_max_abs(const std::vector<double>& values) const {
    require_values(values);
    const auto index = max_abs_index(values);
    return std::accumulate(values.begin() + static_cast<std::ptrdiff_t>(index + 1), values.end(), 1.0, std::multiplies<double>{});
}
