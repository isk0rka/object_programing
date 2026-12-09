#pragma once

#include <cstddef>

#include "figure.h"

class polygon : public figure {
private:
    point position{};
    double angle = 0.0;

protected:
    polygon() = default;
    virtual std::size_t get_vertex_count() const = 0;
    virtual void get_vertices(point* vertices) const = 0;
    polygon(const polygon&) = default;
    polygon(polygon&&) noexcept = default;
    polygon& operator=(const polygon&) = default;
    polygon& operator=(polygon&&) noexcept = default;

    static double check_size(double value);
    static double check_offset(double value);
    static double to_radians(double angle);

public:
    ~polygon() override = default;

    void move(double dx, double dy) override;
    void rotate(double angle) override;
    point get_position() const override;
    double get_angle() const override;
    void draw(figure_renderer& renderer) const override;
};
