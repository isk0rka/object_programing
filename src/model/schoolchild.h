#pragma once

#include "learner.h"

class schoolchild : public learner {
private:
    std::string school;
    int grade;

public:
    schoolchild();
    schoolchild(std::string name, int age, std::string school, int grade);
    schoolchild(const schoolchild&) = default;
    schoolchild(schoolchild&&) noexcept = default;
    schoolchild& operator=(const schoolchild&) = default;
    schoolchild& operator=(schoolchild&&) noexcept = default;
    ~schoolchild() override = default;

    learner_kind get_kind() const noexcept override;
    const std::string& get_institution() const noexcept override;
    int get_level() const noexcept override;
    learner* clone() const override;
};
