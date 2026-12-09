#pragma once

#include "../polygon.h"

class rhombus : public polygon {
private:
    double side;
    double inner_angle;

    static point get_vertex(double side, double angle);

    std::size_t get_vertex_count() const override;
    void get_vertices(point* vertices) const override;

public:
    rhombus();
    rhombus(double side, double angle);
    rhombus(const rhombus&) = default;
    rhombus(rhombus&&) noexcept = default;
    rhombus& operator=(const rhombus&) = default;
    rhombus& operator=(rhombus&&) noexcept = default;
    ~rhombus() override = default;

    double get_area() const override;
    double get_perimeter() const override;
    std::string get_name() const override;
    figure* clone() const override;
};
