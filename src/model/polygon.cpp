#include "polygon.h"

#include <cmath>
#include <numbers>
#include <stdexcept>

double polygon::check_size(double value) {
    if (!std::isfinite(value) || value < 0.000001 || value > 1000000.0) {
        throw std::invalid_argument("Размер должен быть числом от 0.000001 до 1000000.");
    }
    return value;
}

double polygon::check_offset(double value) {
    if (!std::isfinite(value) || std::abs(value) > 1000000.0) {
        throw std::invalid_argument("Смещение должно быть числом от -1000000 до 1000000.");
    }
    return value;
}

double polygon::to_radians(double angle) {
    return angle * std::numbers::pi_v<double> / 180.0;
}

void polygon::move(double dx, double dy) {
    point next{position.x + dx, position.y + dy};

    if (!std::isfinite(next.x) || !std::isfinite(next.y) ||
        std::abs(next.x) > 1000000000.0 || std::abs(next.y) > 1000000000.0) {
        throw std::invalid_argument("Координаты центра должны быть в пределах +/-1000000000.");
    }

    position = next;
}

void polygon::rotate(double angle) {
    if (!std::isfinite(angle)) {
        throw std::invalid_argument("Угол поворота должен быть конечным числом.");
    }

    this->angle = std::fmod(this->angle + std::fmod(angle, 360.0), 360.0);
    if (this->angle < 0.0) {
        this->angle += 360.0;
    }
    if (this->angle >= 360.0) {
        this->angle = 0.0;
    }
}

point polygon::get_position() const {
    return position;
}

double polygon::get_angle() const {
    return angle;
}

void polygon::draw(figure_renderer& renderer) const {
    const std::size_t count = get_vertex_count();
    if (count < 3) {
        throw std::logic_error("Многоугольник должен иметь не менее трёх вершин.");
    }

    point* vertices = new point[count]{};
    try {
        get_vertices(vertices);
        point center{};
        for (std::size_t i = 0; i < count; ++i) {
            if (!std::isfinite(vertices[i].x) || !std::isfinite(vertices[i].y)) {
                throw std::logic_error("Некорректные координаты вершины.");
            }
            center.x += vertices[i].x / static_cast<double>(count);
            center.y += vertices[i].y / static_cast<double>(count);
        }

        const double radians = to_radians(angle);
        const double cosine = std::cos(radians);
        const double sine = std::sin(radians);

        for (std::size_t i = 0; i < count; ++i) {
            const double x = vertices[i].x - center.x;
            const double y = vertices[i].y - center.y;
            vertices[i] = {
                position.x + x * cosine - y * sine,
                position.y + x * sine + y * cosine
            };
        }
        renderer.draw_polygon(vertices, count);
    } catch (...) {
        delete[] vertices;
        throw;
    }
    delete[] vertices;
}
