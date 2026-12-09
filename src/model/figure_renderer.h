#pragma once

#include <cstddef>

#include "point.h"

class figure_renderer {
protected:
    figure_renderer() = default;
    figure_renderer(const figure_renderer&) = default;
    figure_renderer(figure_renderer&&) noexcept = default;
    figure_renderer& operator=(const figure_renderer&) = default;
    figure_renderer& operator=(figure_renderer&&) noexcept = default;

public:
    virtual ~figure_renderer() = default;
    virtual void draw_polygon(const point* vertices, std::size_t count) = 0;
};
