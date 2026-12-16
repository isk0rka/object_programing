#include "student.h"

#include <utility>

student::student()
    : student("Петров Пётр", 20, "МарГУ", 2)
{
}

student::student(std::string name, int age, std::string university, int course)
    : learner(std::move(name), age), university(std::move(university)), course(course)
{
    validate_text(this->university, "Вуз");
    validate_level(course, 1, 8);
}

learner_kind student::get_kind() const noexcept {
    return learner_kind::student;
}

const std::string& student::get_institution() const noexcept {
    return university;
}

int student::get_level() const noexcept {
    return course;
}

learner* student::clone() const {
    return new student(*this);
}
