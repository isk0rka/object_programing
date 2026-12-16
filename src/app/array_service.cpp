#include "array_service.h"

#include <stdexcept>
#include <utility>

array_service::array_service(std::unique_ptr<array_operations> operations) : operations(std::move(operations)) {
    if (!this->operations) {
        throw std::invalid_argument("Алгоритмы обработки массива не заданы.");
    }
}

void array_service::set_values(std::vector<double> values) {
    data.set_values(std::move(values));
}

const std::vector<double>& array_service::get_values() const noexcept {
    return data.get_values();
}

bool array_service::has_values() const noexcept {
    return data.get_size() != 0;
}

std::size_t array_service::max_abs_index() const { return operations->max_abs_index(data.get_values()); }
std::size_t array_service::min_abs_index() const { return operations->min_abs_index(data.get_values()); }
double array_service::sum_abs_after_first_negative() const { return operations->sum_abs_after_first_negative(data.get_values()); }
void array_service::compress(double a, double b) { data.set_values(operations->compress(data.get_values(), a, b)); }
double array_service::sum_after_first_positive() const { return operations->sum_after_first_positive(data.get_values()); }
void array_service::partition_by_integer_part(double a, double b) { data.set_values(operations->partition_by_integer_part(data.get_values(), a, b)); }
std::size_t array_service::count_in_range(double a, double b) const { return operations->count_in_range(data.get_values(), a, b); }
double array_service::sum_after_max() const { return operations->sum_after_max(data.get_values()); }
void array_service::sort_by_abs_desc() { data.set_values(operations->sort_by_abs_desc(data.get_values())); }
std::size_t array_service::count_zero() const { return operations->count_zero(data.get_values()); }
double array_service::sum_after_min() const { return operations->sum_after_min(data.get_values()); }
void array_service::sort_by_abs_asc() { data.set_values(operations->sort_by_abs_asc(data.get_values())); }
std::size_t array_service::count_greater(double limit) const { return operations->count_greater(data.get_values(), limit); }
double array_service::product_after_max_abs() const { return operations->product_after_max_abs(data.get_values()); }
