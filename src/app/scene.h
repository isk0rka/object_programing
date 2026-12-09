#pragma once

#include <cstddef>

#include "../model/figure.h"

class scene {
private:
    figure** figures = nullptr;
    std::size_t size = 0;
    std::size_t capacity = 0;

    void reserve(std::size_t new_capacity);
    void clear() noexcept;
    void swap(scene& other) noexcept;
    figure& require_figure(std::size_t index);

public:
    scene() = default;
    scene(const scene& other);
    scene(scene&& other) noexcept;
    scene& operator=(const scene& other);
    scene& operator=(scene&& other) noexcept;
    ~scene();

    void add_figure(const figure& value);
    void remove_figure(std::size_t index);
    void move_figure(std::size_t index, double dx, double dy);
    void rotate_figure(std::size_t index, double angle);
    const figure& get_figure(std::size_t index) const;
    std::size_t get_size() const;
    void draw(figure_renderer& renderer) const;
};
