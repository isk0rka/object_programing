#include "rectangle.h"

rectangle::rectangle()
    : rectangle(4.0, 2.0)
{
}

rectangle::rectangle(double width, double height)
    : width(check_size(width)), height(check_size(height))
{
}

std::size_t rectangle::get_vertex_count() const {
    return 4;
}

void rectangle::get_vertices(point* vertices) const {
    vertices[0] = {0.0, 0.0};
    vertices[1] = {width, 0.0};
    vertices[2] = {width, height};
    vertices[3] = {0.0, height};
}

double rectangle::get_area() const {
    return width * height;
}

double rectangle::get_perimeter() const {
    return 2.0 * (width + height);
}

std::string rectangle::get_name() const {
    return "Прямоугольник";
}

figure* rectangle::clone() const {
    return new rectangle(*this);
}
