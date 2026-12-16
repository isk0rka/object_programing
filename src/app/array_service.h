#pragma once

#include "../model/array_operations.h"
#include "../model/real_array.h"

#include <cstddef>
#include <memory>
#include <vector>

class array_service {
private:
    real_array data;
    std::unique_ptr<array_operations> operations;

public:
    explicit array_service(std::unique_ptr<array_operations> operations);
    array_service(const array_service&) = delete;
    array_service& operator=(const array_service&) = delete;
    array_service(array_service&&) noexcept = default;
    array_service& operator=(array_service&&) noexcept = default;
    ~array_service() = default;

    void set_values(std::vector<double> values);
    const std::vector<double>& get_values() const noexcept;
    bool has_values() const noexcept;
    std::size_t max_abs_index() const;
    std::size_t min_abs_index() const;
    double sum_abs_after_first_negative() const;
    void compress(double a, double b);
    double sum_after_first_positive() const;
    void partition_by_integer_part(double a, double b);
    std::size_t count_in_range(double a, double b) const;
    double sum_after_max() const;
    void sort_by_abs_desc();
    std::size_t count_zero() const;
    double sum_after_min() const;
    void sort_by_abs_asc();
    std::size_t count_greater(double limit) const;
    double product_after_max_abs() const;
};
