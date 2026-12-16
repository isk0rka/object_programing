#include "../src/app/array_service.h"
#include "../src/infrastructure/console.h"
#include "../src/model/array_operations.h"
#include "../src/model/real_array.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
bool near(double a, double b) {
    return std::abs(a - b) < 0.00000001;
}

template <typename exception, typename operation>
void expect_error(operation operation_to_test) {
    bool caught = false;
    try {
        operation_to_test();
    } catch (const exception&) {
        caught = true;
    }
    assert(caught);
}

void test_operations() {
    standard_array_operations ops;
    const std::vector<double> values{-3.0, 0.0, 4.0, -2.0, 4.0, 1.0};
    assert(ops.max_abs_index(values) == 2);
    assert(ops.min_abs_index(values) == 1);
    assert(near(ops.sum_abs_after_first_negative(values), 11.0));
    assert((ops.compress(values, -2.0, 1.0) == std::vector<double>{-3.0, 4.0, 4.0, 0.0, 0.0, 0.0}));
    assert(near(ops.sum_after_first_positive(values), 3.0));
    assert((ops.partition_by_integer_part(values, -2.0, 1.0) == std::vector<double>{0.0, -2.0, 1.0, -3.0, 4.0, 4.0}));
    assert(ops.count_in_range(values, -2.0, 1.0) == 3);
    assert(near(ops.sum_after_max(values), 3.0));
    assert((ops.sort_by_abs_desc(values) == std::vector<double>{4.0, 4.0, -3.0, -2.0, 1.0, 0.0}));
    assert(ops.count_zero(values) == 1);
    assert(near(ops.sum_after_min(values), 7.0));
    assert((ops.sort_by_abs_asc(values) == std::vector<double>{0.0, 1.0, -2.0, -3.0, 4.0, 4.0}));
    assert(ops.count_greater(values, 0.0) == 3);
    assert(near(ops.product_after_max_abs(values), -8.0));
    assert(near(ops.product_after_max_abs({1.0, -9.0}), 1.0));
    assert(near(ops.sum_after_max({1.0, 5.0}), 0.0));
    assert(near(ops.sum_after_min({-2.0, 4.0}), 4.0));
    assert((ops.partition_by_integer_part({-1.9, -0.5, 1.8, 2.9}, -1.0, 1.0) == std::vector<double>{-1.9, -0.5, 1.8, 2.9}));
    assert((ops.compress({1.0, 2.0}, 0.0, 3.0) == std::vector<double>{0.0, 0.0}));
    assert(ops.count_zero({-0.0, 0.0, 1.0}) == 2);
    assert(ops.max_abs_index({-4.0, 4.0}) == 0);
    assert(ops.min_abs_index({-1.0, 1.0}) == 0);
    expect_error<std::domain_error>([&] { (void)ops.sum_abs_after_first_negative({1.0, 2.0}); });
    expect_error<std::domain_error>([&] { (void)ops.sum_after_first_positive({-1.0, 0.0}); });
    expect_error<std::invalid_argument>([&] { (void)ops.compress(values, 3.0, 2.0); });
    expect_error<std::invalid_argument>([&] { (void)ops.count_in_range({}, 0.0, 1.0); });
    expect_error<std::invalid_argument>([&] { (void)ops.count_greater(values, std::numeric_limits<double>::infinity()); });
}

void test_service() {
    expect_error<std::invalid_argument>([] { array_service invalid(nullptr); });
    array_service data(std::make_unique<standard_array_operations>());
    assert(!data.has_values());
    data.set_values({-3.0, 2.0, 0.0, 4.0});
    assert(data.has_values());
    assert(data.max_abs_index() == 3);
    data.compress(-1.0, 2.0);
    assert((data.get_values() == std::vector<double>{-3.0, 4.0, 0.0, 0.0}));
    data.sort_by_abs_asc();
    assert((data.get_values() == std::vector<double>{0.0, 0.0, -3.0, 4.0}));
    data.partition_by_integer_part(-3.0, 0.0);
    assert((data.get_values() == std::vector<double>{0.0, 0.0, -3.0, 4.0}));
    expect_error<std::invalid_argument>([&] { data.set_values({1.0, std::numeric_limits<double>::quiet_NaN()}); });
    assert(data.get_values().size() == 4);
    expect_error<std::invalid_argument>([&] { data.set_values({}); });
    assert(data.get_values().size() == 4);
}

void test_console() {
    array_service data(std::make_unique<standard_array_operations>());
    std::istringstream input("6\n10\n4\n-3\n2\n0\n4\n1\n2\n-1\n2\n11\n5\n6\n8\n0\n0\n");
    std::ostringstream output;
    console interface(data, input, output);
    interface.run();
    assert(output.str().find("Сначала введите массив") != std::string::npos);
    assert(output.str().find("Номер максимального по модулю: 4") != std::string::npos);
    assert(output.str().find("Сумма модулей после первого отрицательного: 6") != std::string::npos);
    assert(output.str().find("Количество нулевых элементов: 2") != std::string::npos);
    assert(output.str().find("Работа программы завершена.") != std::string::npos);
    std::istringstream incomplete("10\n2\n1\n");
    std::ostringstream incomplete_output;
    console another(data, incomplete, incomplete_output);
    another.run();
    assert(incomplete_output.str().find("Ввод завершён") != std::string::npos);
    assert(data.get_values().size() == 4);
}
}

int main() {
    test_operations();
    test_service();
    test_console();
    std::cout << "Все тесты успешно пройдены.\n";
}
