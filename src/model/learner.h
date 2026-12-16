#pragma once

#include <string>

enum class learner_kind {
    schoolchild,
    student
};

class learner {
private:
    std::string name;
    int age;

protected:
    learner(std::string name, int age);
    learner(const learner&) = default;
    learner(learner&&) noexcept = default;
    learner& operator=(const learner&) = default;
    learner& operator=(learner&&) noexcept = default;

    static void validate_text(const std::string& value, const std::string& field);
    static void validate_level(int value, int minimum, int maximum);

public:
    virtual ~learner() = default;

    const std::string& get_name() const noexcept;
    int get_age() const noexcept;
    virtual learner_kind get_kind() const noexcept = 0;
    virtual const std::string& get_institution() const noexcept = 0;
    virtual int get_level() const noexcept = 0;
    virtual learner* clone() const = 0;
};
