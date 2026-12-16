#pragma once

#include <cstddef>

#include "../model/learner.h"

class registry {
private:
    learner** learners = nullptr;
    std::size_t size = 0;
    std::size_t capacity = 0;

    void reserve(std::size_t requested);
    void clear() noexcept;
    void swap(registry& other) noexcept;

public:
    registry() = default;
    registry(const registry& other);
    registry(registry&& other) noexcept;
    registry& operator=(const registry& other);
    registry& operator=(registry&& other) noexcept;
    ~registry();

    void add(const learner& value);
    void remove(std::size_t index);
    void sort_by_age();
    const learner& get(std::size_t index) const;
    std::size_t get_size() const noexcept;
    std::size_t count(learner_kind kind) const noexcept;
};
