#include "scene.h"

#include <limits>
#include <stdexcept>
#include <utility>

scene::scene(const scene& other) {
    try {
        reserve(other.size);
        for (std::size_t i = 0; i < other.size; ++i) {
            add_figure(*other.figures[i]);
        }
    } catch (...) {
        clear();
        throw;
    }
}

scene::scene(scene&& other) noexcept {
    swap(other);
}

scene& scene::operator=(const scene& other) {
    if (this != &other) {
        scene copy(other);
        swap(copy);
    }
    return *this;
}

scene& scene::operator=(scene&& other) noexcept {
    if (this != &other) {
        clear();
        swap(other);
    }
    return *this;
}

scene::~scene() {
    clear();
}

void scene::clear() noexcept {
    for (std::size_t i = 0; i < size; ++i) {
        delete figures[i];
    }
    delete[] figures;
    figures = nullptr;
    size = 0;
    capacity = 0;
}

void scene::swap(scene& other) noexcept {
    std::swap(figures, other.figures);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
}

void scene::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity) {
        return;
    }
    figure** next = new figure*[new_capacity]{};
    for (std::size_t i = 0; i < size; ++i) {
        next[i] = figures[i];
    }
    delete[] figures;
    figures = next;
    capacity = new_capacity;
}

figure& scene::require_figure(std::size_t index) {
    if (index >= size) {
        throw std::out_of_range("Фигура с таким номером не найдена.");
    }
    return *figures[index];
}

void scene::add_figure(const figure& value) {
    if (size == capacity) {
        if (capacity > std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Достигнут предел размера сцены.");
        }
        reserve(capacity == 0 ? 4 : capacity * 2);
    }
    figure* copy = value.clone();
    if (copy == nullptr) {
        throw std::logic_error("Не удалось скопировать фигуру.");
    }
    figures[size++] = copy;
}

void scene::remove_figure(std::size_t index) {
    require_figure(index);
    delete figures[index];
    for (std::size_t i = index; i + 1 < size; ++i) {
        figures[i] = figures[i + 1];
    }
    figures[--size] = nullptr;
}

void scene::move_figure(std::size_t index, double dx, double dy) {
    require_figure(index).move(dx, dy);
}

void scene::rotate_figure(std::size_t index, double angle) {
    require_figure(index).rotate(angle);
}

const figure& scene::get_figure(std::size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Фигура с таким номером не найдена.");
    }
    return *figures[index];
}

std::size_t scene::get_size() const {
    return size;
}

void scene::draw(figure_renderer& renderer) const {
    for (std::size_t i = 0; i < size; ++i) {
        figures[i]->draw(renderer);
    }
}
