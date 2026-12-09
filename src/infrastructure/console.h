#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

#include "../app/scene.h"

class console {
private:
    scene& data;
    std::istream& input;
    std::ostream& output;

    std::string read_line(const std::string& prompt);
    double read_number(const std::string& prompt);
    std::size_t read_index();
    void print_figures() const;
    bool execute(const std::string& command);

public:
    console(scene& data, std::istream& input, std::ostream& output);
    console(const console&) = delete;
    console(console&&) = delete;
    console& operator=(const console&) = delete;
    console& operator=(console&&) = delete;
    ~console() = default;

    void run();
};
