#pragma once

#include <iosfwd>

#include "../model/figure_renderer.h"

class console_renderer : public figure_renderer {
private:
    struct outline {
        point* vertices;
        std::size_t count;
        outline* next;
    };

    outline* first = nullptr;
    outline* last = nullptr;

    void clear() noexcept;
    void swap(console_renderer& other) noexcept;

public:
    console_renderer() = default;
    console_renderer(const console_renderer& other);
    console_renderer(console_renderer&& other) noexcept;
    console_renderer& operator=(const console_renderer& other);
    console_renderer& operator=(console_renderer&& other) noexcept;
    ~console_renderer() override;

    void draw_polygon(const point* vertices, std::size_t count) override;
    void print(std::ostream& output) const;
};
