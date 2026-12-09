#include "console_renderer.h"

#include <algorithm>
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

static constexpr int columns = 61;
static constexpr int rows = 25;

static void draw_line(char (&canvas)[rows][columns], int x0, int y0, int x1, int y1) {
    const int dx = std::abs(x1 - x0);
    const int dy = -std::abs(y1 - y0);
    const int sx = x0 < x1 ? 1 : -1;
    const int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    while (true) {
        canvas[y0][x0] = '*';
        if (x0 == x1 && y0 == y1) {
            break;
        }
        const int doubled = 2 * error;
        if (doubled >= dy) {
            error += dy;
            x0 += sx;
        }
        if (doubled <= dx) {
            error += dx;
            y0 += sy;
        }
    }
}

console_renderer::console_renderer(const console_renderer& other) {
    try {
        for (const outline* value = other.first; value != nullptr; value = value->next) {
            draw_polygon(value->vertices, value->count);
        }
    } catch (...) {
        clear();
        throw;
    }
}

console_renderer::console_renderer(console_renderer&& other) noexcept {
    swap(other);
}

console_renderer& console_renderer::operator=(const console_renderer& other) {
    if (this != &other) {
        console_renderer copy(other);
        swap(copy);
    }
    return *this;
}

console_renderer& console_renderer::operator=(console_renderer&& other) noexcept {
    if (this != &other) {
        clear();
        swap(other);
    }
    return *this;
}

console_renderer::~console_renderer() {
    clear();
}

void console_renderer::clear() noexcept {
    while (first != nullptr) {
        outline* next = first->next;
        delete[] first->vertices;
        delete first;
        first = next;
    }
    last = nullptr;
}

void console_renderer::swap(console_renderer& other) noexcept {
    std::swap(first, other.first);
    std::swap(last, other.last);
}

void console_renderer::draw_polygon(const point* vertices, std::size_t count) {
    if (vertices == nullptr || count < 3) {
        throw std::invalid_argument("Некорректный контур фигуры.");
    }
    for (std::size_t i = 0; i < count; ++i) {
        if (!std::isfinite(vertices[i].x) || !std::isfinite(vertices[i].y) ||
            std::abs(vertices[i].x) > 2000000000.0 || std::abs(vertices[i].y) > 2000000000.0) {
            throw std::invalid_argument("Некорректные координаты контура.");
        }
    }

    outline* value = new outline{nullptr, count, nullptr};
    try {
        value->vertices = new point[count];
        for (std::size_t i = 0; i < count; ++i) {
            value->vertices[i] = vertices[i];
        }
    } catch (...) {
        delete[] value->vertices;
        delete value;
        throw;
    }

    if (last == nullptr) {
        first = value;
    } else {
        last->next = value;
    }
    last = value;
}

void console_renderer::print(std::ostream& output) const {
    if (first == nullptr) {
        output << "На плоскости нет фигур.\n";
        return;
    }

    double min_x = first->vertices[0].x;
    double max_x = min_x;
    double min_y = first->vertices[0].y;
    double max_y = min_y;

    for (const outline* item = first; item != nullptr; item = item->next) {
        for (std::size_t i = 0; i < item->count; ++i) {
            const point& value = item->vertices[i];
            min_x = std::min(min_x, value.x);
            max_x = std::max(max_x, value.x);
            min_y = std::min(min_y, value.y);
            max_y = std::max(max_y, value.y);
        }
    }

    const double center_x = min_x + (max_x - min_x) / 2.0;
    const double center_y = min_y + (max_y - min_y) / 2.0;
    const double scale = std::max({(max_x - min_x) / (columns - 3),
                                  (max_y - min_y) / (2.0 * (rows - 3)), 0.000000001});
    const auto to_x = [&](double x) {
        return std::clamp(static_cast<int>(std::lround((x - center_x) / scale + (columns - 1) / 2.0)),
                          0, columns - 1);
    };
    const auto to_y = [&](double y) {
        return std::clamp(static_cast<int>(std::lround(-(y - center_y) / (2.0 * scale) + (rows - 1) / 2.0)),
                          0, rows - 1);
    };

    char canvas[rows][columns];
    for (auto& line : canvas) {
        std::fill_n(line, columns, ' ');
    }
    const bool show_y_axis = std::abs(center_x) <= scale * (columns - 1) / 2.0;
    const bool show_x_axis = std::abs(center_y) <= scale * (rows - 1);

    if (show_x_axis) {
        std::fill_n(canvas[to_y(0.0)], columns, '-');
        canvas[to_y(0.0)][columns - 1] = 'X';
    }
    if (show_y_axis) {
        for (auto& line : canvas) {
            line[to_x(0.0)] = '|';
        }
        canvas[0][to_x(0.0)] = 'Y';
    }
    if (show_x_axis && show_y_axis) {
        canvas[to_y(0.0)][to_x(0.0)] = '+';
    }

    for (const outline* item = first; item != nullptr; item = item->next) {
        for (std::size_t i = 0; i < item->count; ++i) {
            const point& a = item->vertices[i];
            const point& b = item->vertices[(i + 1) % item->count];
            draw_line(canvas, to_x(a.x), to_y(a.y), to_x(b.x), to_y(b.y));
        }
    }

    output << '+' << std::string(columns, '-') << "+\n";
    for (const auto& line : canvas) {
        output << '|';
        output.write(line, columns);
        output << "|\n";
    }
    output << '+' << std::string(columns, '-') << "+\n"
           << "X: [" << min_x << ", " << max_x << "] | Y: ["
           << min_y << ", " << max_y << "]\n";
}
