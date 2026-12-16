#include "registry.h"

#include <limits>
#include <stdexcept>
#include <utility>

registry::registry(const registry& other) {
    try {
        reserve(other.size);
        for (std::size_t i = 0; i < other.size; ++i) {
            add(*other.learners[i]);
        }
    } catch (...) {
        clear();
        throw;
    }
}

registry::registry(registry&& other) noexcept {
    swap(other);
}

registry& registry::operator=(const registry& other) {
    if (this != &other) {
        registry copy(other);
        swap(copy);
    }
    return *this;
}

registry& registry::operator=(registry&& other) noexcept {
    if (this != &other) {
        clear();
        swap(other);
    }
    return *this;
}

registry::~registry() {
    clear();
}

void registry::reserve(std::size_t requested) {
    if (requested <= capacity) {
        return;
    }
    learner** next = new learner*[requested]{};
    for (std::size_t i = 0; i < size; ++i) {
        next[i] = learners[i];
    }
    delete[] learners;
    learners = next;
    capacity = requested;
}

void registry::clear() noexcept {
    for (std::size_t i = 0; i < size; ++i) {
        delete learners[i];
    }
    delete[] learners;
    learners = nullptr;
    size = 0;
    capacity = 0;
}

void registry::swap(registry& other) noexcept {
    std::swap(learners, other.learners);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
}

void registry::add(const learner& value) {
    if (size == capacity) {
        if (capacity > std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Слишком много учащихся.");
        }
        reserve(capacity == 0 ? 4 : capacity * 2);
    }
    learner* copy = value.clone();
    if (copy == nullptr) {
        throw std::logic_error("Ошибка копирования учащегося.");
    }
    learners[size++] = copy;
}

void registry::remove(std::size_t index) {
    if (index >= size) {
        throw std::out_of_range("Учащийся с таким номером не найден.");
    }
    delete learners[index];
    for (std::size_t i = index; i + 1 < size; ++i) {
        learners[i] = learners[i + 1];
    }
    learners[--size] = nullptr;
}

void registry::sort_by_age() {
    for (std::size_t i = 1; i < size; ++i) {
        learner* value = learners[i];
        std::size_t j = i;
        while (j > 0 && learners[j - 1]->get_age() > value->get_age()) {
            learners[j] = learners[j - 1];
            --j;
        }
        learners[j] = value;
    }
}

const learner& registry::get(std::size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Учащийся с таким номером не найден.");
    }
    return *learners[index];
}

std::size_t registry::get_size() const noexcept {
    return size;
}

std::size_t registry::count(learner_kind kind) const noexcept {
    std::size_t result = 0;
    for (std::size_t i = 0; i < size; ++i) {
        if (learners[i]->get_kind() == kind) {
            ++result;
        }
    }
    return result;
}
