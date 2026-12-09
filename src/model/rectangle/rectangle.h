#pragma once

#include "../polygon.h"

class rectangle : public polygon {
private:
    double width;
    double height;

    std::size_t get_vertex_count() const override;
    void get_vertices(point* vertices) const override;

public:
    rectangle();
    rectangle(double width, double height);
    rectangle(const rectangle&) = default;
    rectangle(rectangle&&) noexcept = default;
    rectangle& operator=(const rectangle&) = default;
    rectangle& operator=(rectangle&&) noexcept = default;
    ~rectangle() override = default;

    double get_area() const override;
    double get_perimeter() const override;
    std::string get_name() const override;
    figure* clone() const override;
};
