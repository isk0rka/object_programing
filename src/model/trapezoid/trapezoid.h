#pragma once

#include "../polygon.h"

class trapezoid : public polygon {
private:
    double bottom;
    double top;
    double height;
    double offset;

    std::size_t get_vertex_count() const override;
    void get_vertices(point* vertices) const override;

public:
    trapezoid();
    trapezoid(double bottom, double top, double height, double offset);
    trapezoid(const trapezoid&) = default;
    trapezoid(trapezoid&&) noexcept = default;
    trapezoid& operator=(const trapezoid&) = default;
    trapezoid& operator=(trapezoid&&) noexcept = default;
    ~trapezoid() override = default;

    double get_area() const override;
    double get_perimeter() const override;
    std::string get_name() const override;
    figure* clone() const override;
};
