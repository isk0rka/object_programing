#pragma once

#include <iosfwd>
#include <string>

#include "../app/registry.h"

class console {
private:
    registry& data;
    std::istream& input;
    std::ostream& output;

    std::string read_line(const std::string& prompt);
    std::string read_required(const std::string& prompt);
    int read_integer(const std::string& prompt, int minimum, int maximum);
    void print(const learner& value, std::size_t number) const;
    void print_all() const;
    void print_kind(learner_kind kind) const;
    bool execute(const std::string& command);

public:
    console(registry& data, std::istream& input, std::ostream& output);
    console(const console&) = delete;
    console(console&&) = delete;
    console& operator=(const console&) = delete;
    console& operator=(console&&) = delete;
    ~console() = default;

    void run();
};
