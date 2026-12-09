#include "trapezoid.h"

#include <cmath>
#include <stdexcept>

trapezoid::trapezoid()
    : trapezoid(6.0, 4.0, 3.0, 1.0)
{
}

trapezoid::trapezoid(double bottom, double top, double height, double offset)
    : bottom(check_size(bottom)), top(check_size(top)),
      height(check_size(height)), offset(check_offset(offset))
{
    if (bottom == top) {
        throw std::invalid_argument("Основания трапеции должны иметь разную длину.");
    }
}

std::size_t trapezoid::get_vertex_count() const {
    return 4;
}

void trapezoid::get_vertices(point* vertices) const {
    vertices[0] = {0.0, 0.0};
    vertices[1] = {bottom, 0.0};
    vertices[2] = {offset + top, height};
    vertices[3] = {offset, height};
}

double trapezoid::get_area() const {
    return (bottom + top) * height / 2.0;
}

double trapezoid::get_perimeter() const {
    return bottom + top + std::hypot(offset, height) +
           std::hypot(offset + top - bottom, height);
}

std::string trapezoid::get_name() const {
    return "Трапеция";
}

figure* trapezoid::clone() const {
    return new trapezoid(*this);
}
