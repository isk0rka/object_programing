#include "triangle.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

triangle::triangle()
    : triangle(3.0, 4.0, 5.0)
{
}

triangle::triangle(double a, double b, double c)
    : a(a), b(b), c(c)
{
    calculate_area(a, b, c);
}

std::size_t triangle::get_vertex_count() const {
    return 3;
}

void triangle::get_vertices(point* vertices) const {
    vertices[0] = {0.0, 0.0};
    vertices[1] = {c, 0.0};
    vertices[2] = get_vertex(a, b, c);
}

double triangle::calculate_area(double a, double b, double c) {
    double sides[3]{check_size(a), check_size(b), check_size(c)};
    std::sort(sides, sides + 3);

    const long double x = sides[2];
    const long double y = sides[1];
    const long double z = sides[0];

    if (z <= x - y) {
        throw std::invalid_argument("Стороны не образуют треугольник.");
    }

    return static_cast<double>(std::sqrt((x + (y + z)) * (z - (x - y)) *
                                         (z + (x - y)) * (x + (y - z))) / 4.0L);
}

point triangle::get_vertex(double a, double b, double c) {
    const double area = calculate_area(a, b, c);
    const long double x = ((static_cast<long double>(a) - b) *
                           (static_cast<long double>(a) + b) +
                           static_cast<long double>(c) * c) / (2.0L * c);
    return {static_cast<double>(x), 2.0 * area / c};
}

double triangle::get_area() const {
    return calculate_area(a, b, c);
}

double triangle::get_perimeter() const {
    return a + b + c;
}

std::string triangle::get_name() const {
    return "Треугольник";
}

figure* triangle::clone() const {
    return new triangle(*this);
}
