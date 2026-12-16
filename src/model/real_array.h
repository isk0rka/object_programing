#pragma once

#include <cstddef>
#include <vector>

class real_array {
private:
    std::vector<double> values;

public:
    real_array() = default;
    explicit real_array(std::vector<double> values);

    void set_values(std::vector<double> next);
    const std::vector<double>& get_values() const noexcept;
    std::size_t get_size() const noexcept;
};
