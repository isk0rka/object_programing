#pragma once

#include "../app/array_service.h"

#include <iosfwd>
#include <string>
#include <utility>

class console {
private:
    array_service& data;
    std::istream& input;
    std::ostream& output;

    std::string read_line(const std::string& prompt);
    double read_number(const std::string& prompt);
    std::size_t read_size();
    std::pair<double, double> read_range();
    void input_array();
    void print_array() const;
    void execute(int command);

public:
    console(array_service& data, std::istream& input, std::ostream& output);
    console(const console&) = delete;
    console& operator=(const console&) = delete;
    console(console&&) = delete;
    console& operator=(console&&) = delete;
    ~console() = default;

    void run();
};
