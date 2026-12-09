#include "rhombus.h"

#include <cmath>
#include <stdexcept>

rhombus::rhombus()
    : rhombus(4.0, 60.0)
{
}

rhombus::rhombus(double side, double angle)
    : side(side), inner_angle(angle)
{
    get_vertex(side, angle);
}

std::size_t rhombus::get_vertex_count() const {
    return 4;
}

void rhombus::get_vertices(point* vertices) const {
    const point vertex = get_vertex(side, inner_angle);
    vertices[0] = {0.0, 0.0};
    vertices[1] = {side, 0.0};
    vertices[2] = {side + vertex.x, vertex.y};
    vertices[3] = vertex;
}

point rhombus::get_vertex(double side, double angle) {
    check_size(side);
    if (!std::isfinite(angle) || angle <= 0.0 || angle >= 180.0) {
        throw std::invalid_argument("Внутренний угол ромба должен быть между 0 и 180 градусами.");
    }

    const double radians = to_radians(angle);
    const double height = side * std::sin(radians);
    if (height <= 0.0 || side * height <= 0.0) {
        throw std::invalid_argument("Высота ромба слишком мала.");
    }
    return {side * std::cos(radians), height};
}

double rhombus::get_area() const {
    return side * side * std::sin(to_radians(inner_angle));
}

double rhombus::get_perimeter() const {
    return 4.0 * side;
}

std::string rhombus::get_name() const {
    return "Ромб";
}

figure* rhombus::clone() const {
    return new rhombus(*this);
}
