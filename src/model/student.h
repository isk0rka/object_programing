#pragma once

#include "learner.h"

class student : public learner {
private:
    std::string university;
    int course;

public:
    student();
    student(std::string name, int age, std::string university, int course);
    student(const student&) = default;
    student(student&&) noexcept = default;
    student& operator=(const student&) = default;
    student& operator=(student&&) noexcept = default;
    ~student() override = default;

    learner_kind get_kind() const noexcept override;
    const std::string& get_institution() const noexcept override;
    int get_level() const noexcept override;
    learner* clone() const override;
};
