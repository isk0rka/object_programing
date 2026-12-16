#pragma once

#include <cstddef>
#include <vector>

class array_operations {
public:
    virtual ~array_operations() = default;

    virtual std::size_t max_abs_index(const std::vector<double>& values) const = 0;
    virtual std::size_t min_abs_index(const std::vector<double>& values) const = 0;
    virtual double sum_abs_after_first_negative(const std::vector<double>& values) const = 0;
    virtual std::vector<double> compress(const std::vector<double>& values, double a, double b) const = 0;
    virtual double sum_after_first_positive(const std::vector<double>& values) const = 0;
    virtual std::vector<double> partition_by_integer_part(const std::vector<double>& values, double a, double b) const = 0;
    virtual std::size_t count_in_range(const std::vector<double>& values, double a, double b) const = 0;
    virtual double sum_after_max(const std::vector<double>& values) const = 0;
    virtual std::vector<double> sort_by_abs_desc(const std::vector<double>& values) const = 0;
    virtual std::size_t count_zero(const std::vector<double>& values) const = 0;
    virtual double sum_after_min(const std::vector<double>& values) const = 0;
    virtual std::vector<double> sort_by_abs_asc(const std::vector<double>& values) const = 0;
    virtual std::size_t count_greater(const std::vector<double>& values, double limit) const = 0;
    virtual double product_after_max_abs(const std::vector<double>& values) const = 0;
};

class standard_array_operations final : public array_operations {
public:
    std::size_t max_abs_index(const std::vector<double>& values) const override;
    std::size_t min_abs_index(const std::vector<double>& values) const override;
    double sum_abs_after_first_negative(const std::vector<double>& values) const override;
    std::vector<double> compress(const std::vector<double>& values, double a, double b) const override;
    double sum_after_first_positive(const std::vector<double>& values) const override;
    std::vector<double> partition_by_integer_part(const std::vector<double>& values, double a, double b) const override;
    std::size_t count_in_range(const std::vector<double>& values, double a, double b) const override;
    double sum_after_max(const std::vector<double>& values) const override;
    std::vector<double> sort_by_abs_desc(const std::vector<double>& values) const override;
    std::size_t count_zero(const std::vector<double>& values) const override;
    double sum_after_min(const std::vector<double>& values) const override;
    std::vector<double> sort_by_abs_asc(const std::vector<double>& values) const override;
    std::size_t count_greater(const std::vector<double>& values, double limit) const override;
    double product_after_max_abs(const std::vector<double>& values) const override;
};
