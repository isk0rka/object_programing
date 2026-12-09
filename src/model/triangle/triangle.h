#pragma once

#include "../polygon.h"

class triangle : public polygon {
private:
    double a;
    double b;
    double c;

    static point get_vertex(double a, double b, double c);
    static double calculate_area(double a, double b, double c);

    std::size_t get_vertex_count() const override;
    void get_vertices(point* vertices) const override;

public:
    triangle();
    triangle(double a, double b, double c);
    triangle(const triangle&) = default;
    triangle(triangle&&) noexcept = default;
    triangle& operator=(const triangle&) = default;
    triangle& operator=(triangle&&) noexcept = default;
    ~triangle() override = default;

    double get_area() const override;
    double get_perimeter() const override;
    std::string get_name() const override;
    figure* clone() const override;
};
