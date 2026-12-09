#pragma once

#include <string>

#include "figure_renderer.h"

class figure {
protected:
    figure() = default;
    figure(const figure&) = default;
    figure(figure&&) noexcept = default;
    figure& operator=(const figure&) = default;
    figure& operator=(figure&&) noexcept = default;

public:
    virtual ~figure() = default;

    virtual void move(double dx, double dy) = 0;
    virtual void rotate(double angle) = 0;
    virtual double get_area() const = 0;
    virtual double get_perimeter() const = 0;
    virtual point get_position() const = 0;
    virtual double get_angle() const = 0;
    virtual std::string get_name() const = 0;
    virtual void draw(figure_renderer& renderer) const = 0;
    virtual figure* clone() const = 0;
};
