#include "schoolchild.h"

#include <utility>

schoolchild::schoolchild()
    : schoolchild("Иванов Иван", 14, "Школа № 1", 8)
{
}

schoolchild::schoolchild(std::string name, int age, std::string school, int grade)
    : learner(std::move(name), age), school(std::move(school)), grade(grade)
{
    validate_text(this->school, "Школа");
    validate_level(grade, 1, 11);
}

learner_kind schoolchild::get_kind() const noexcept {
    return learner_kind::schoolchild;
}

const std::string& schoolchild::get_institution() const noexcept {
    return school;
}

int schoolchild::get_level() const noexcept {
    return grade;
}

learner* schoolchild::clone() const {
    return new schoolchild(*this);
}
