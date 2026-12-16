#include "learner.h"

#include <stdexcept>
#include <utility>

learner::learner(std::string name, int age)
    : name(std::move(name)), age(age)
{
    validate_text(this->name, "ФИО");
    validate_level(age, 1, 120);
}

void learner::validate_text(const std::string& value, const std::string& field) {
    if (value.find_first_not_of(" \t\r\n\v\f") == std::string::npos ||
        value.find('\0') != std::string::npos) {
        throw std::invalid_argument(field + " не может быть пустым.");
    }
}

void learner::validate_level(int value, int minimum, int maximum) {
    if (value < minimum || value > maximum) {
        throw std::invalid_argument("Число должно быть в диапазоне от " +
                                    std::to_string(minimum) + " до " +
                                    std::to_string(maximum) + ".");
    }
}

const std::string& learner::get_name() const noexcept {
    return name;
}

int learner::get_age() const noexcept {
    return age;
}
