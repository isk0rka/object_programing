#include "../src/app/scene.h"
#include "../src/infrastructure/console.h"
#include "../src/infrastructure/console_renderer.h"
#include "../src/model/triangle/triangle.h"
#include "../src/model/rectangle/rectangle.h"
#include "../src/model/rhombus/rhombus.h"
#include "../src/model/trapezoid/trapezoid.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

struct test_outline {
    point vertices[8]{};
    std::size_t count = 0;

    std::size_t size() const { return count; }
    const point& operator[](std::size_t index) const { return vertices[index]; }
};

struct test_outlines {
    test_outline values[16]{};
    std::size_t count = 0;

    std::size_t size() const { return count; }
    const test_outline& front() const { return values[0]; }
};

class test_renderer : public figure_renderer {
public:
    test_outlines polygons;

    test_renderer() = default;
    test_renderer(const test_renderer&) = default;
    test_renderer(test_renderer&&) noexcept = default;
    test_renderer& operator=(const test_renderer&) = default;
    test_renderer& operator=(test_renderer&&) noexcept = default;
    ~test_renderer() override = default;

    void draw_polygon(const point* vertices, std::size_t count) override {
        assert(polygons.count < 16 && count <= 8);
        test_outline& value = polygons.values[polygons.count++];
        value.count = count;
        for (std::size_t i = 0; i < count; ++i) {
            value.vertices[i] = vertices[i];
        }
    }
};

class test_pentagon : public polygon {
private:
    std::size_t get_vertex_count() const override { return 5; }
    void get_vertices(point* vertices) const override {
        vertices[0] = {0.0, 0.0};
        vertices[1] = {4.0, 0.0};
        vertices[2] = {4.0, 2.0};
        vertices[3] = {2.0, 3.0};
        vertices[4] = {0.0, 2.0};
    }

public:
    test_pentagon() = default;
    test_pentagon(const test_pentagon&) = default;
    test_pentagon(test_pentagon&&) noexcept = default;
    test_pentagon& operator=(const test_pentagon&) = default;
    test_pentagon& operator=(test_pentagon&&) noexcept = default;
    ~test_pentagon() override = default;

    double get_area() const override { return 10.0; }
    double get_perimeter() const override { return 8.0 + 2.0 * std::sqrt(5.0); }
    std::string get_name() const override { return "Пятиугольник"; }
    figure* clone() const override { return new test_pentagon(*this); }
};

static bool near(double a, double b) {
    return std::abs(a - b) < 0.00000001;
}

static bool near_point(point a, point b) {
    return near(a.x, b.x) && near(a.y, b.y);
}

template <typename exception, typename operation>
static void expect_error(operation run) {
    bool caught = false;
    try {
        run();
    } catch (const exception&) {
        caught = true;
    }
    assert(caught);
}

static double outline_area(const test_outline& vertices) {
    double area = 0.0;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        const point a = vertices[i];
        const point b = vertices[(i + 1) % vertices.size()];
        area += a.x * b.y - a.y * b.x;
    }
    return std::abs(area) / 2.0;
}

static double outline_perimeter(const test_outline& vertices) {
    double perimeter = 0.0;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        const point a = vertices[i];
        const point b = vertices[(i + 1) % vertices.size()];
        perimeter += std::hypot(a.x - b.x, a.y - b.y);
    }
    return perimeter;
}

static void test_geometry(figure& value, double area, double perimeter, std::size_t count) {
    assert(near(value.get_area(), area));
    assert(near(value.get_perimeter(), perimeter));
    test_renderer before;
    value.draw(before);
    assert(before.polygons.size() == 1);
    assert(before.polygons.front().size() == count);
    assert(near(outline_area(before.polygons.front()), area));
    assert(near(outline_perimeter(before.polygons.front()), perimeter));

    value.move(7.0, -3.0);
    value.rotate(90.0);
    test_renderer after;
    value.draw(after);
    for (std::size_t i = 0; i < count; ++i) {
        const point a = before.polygons.front()[i];
        const point b = after.polygons.front()[i];
        assert(near_point(b, {7.0 - a.y, -3.0 + a.x}));
    }
    assert(near(outline_area(after.polygons.front()), area));
    assert(near(outline_perimeter(after.polygons.front()), perimeter));
    assert(near(value.get_area(), area));
    assert(near(value.get_perimeter(), perimeter));
    assert(near_point(value.get_position(), {7.0, -3.0}));
    assert(near(value.get_angle(), 90.0));
    value.rotate(-450.0);
    assert(near(value.get_angle(), 0.0));
    value.rotate(720.0);
    assert(near(value.get_angle(), 0.0));
}

template <typename shape>
static void test_special_members(const shape& original) {
    shape copied(original);
    assert(near(copied.get_area(), original.get_area()));
    assert(near_point(copied.get_position(), original.get_position()));
    copied.move(1.0, 2.0);
    assert(!near_point(copied.get_position(), original.get_position()));
    shape assigned;
    assigned = copied;
    assert(near_point(assigned.get_position(), copied.get_position()));
    shape moved(std::move(copied));
    assert(near_point(moved.get_position(), assigned.get_position()));
    shape move_assigned;
    move_assigned = std::move(assigned);
    assert(near_point(move_assigned.get_position(), moved.get_position()));
    assert(near(move_assigned.get_perimeter(), original.get_perimeter()));
}

static void test_scene() {
    scene data;
    data.add_figure(triangle());
    data.add_figure(rectangle(4.0, 3.0));
    data.add_figure(rhombus());
    data.add_figure(trapezoid());
    data.move_figure(1, 5.0, 3.0);
    data.rotate_figure(1, 30.0);
    scene copied(data);
    assert(copied.get_size() == 4);
    assert(&data.get_figure(1) != &copied.get_figure(1));
    assert(dynamic_cast<const rectangle*>(&copied.get_figure(1)) != nullptr);
    assert(near(copied.get_figure(1).get_angle(), 30.0));
    assert(near_point(copied.get_figure(1).get_position(), {5.0, 3.0}));
    copied.move_figure(1, 5.0, 0.0);
    copied.remove_figure(0);
    assert(data.get_size() == 4);
    assert(near_point(data.get_figure(1).get_position(), {5.0, 3.0}));
    scene assigned;
    assigned = data;
    const scene& alias = assigned;
    assigned = alias;
    assert(assigned.get_size() == 4);
    assert(&assigned.get_figure(0) != &data.get_figure(0));
    scene moved(std::move(assigned));
    assert(moved.get_size() == 4);
    assert(assigned.get_size() == 0);
    scene move_assigned;
    move_assigned = std::move(moved);
    assert(move_assigned.get_size() == 4);
    assert(moved.get_size() == 0);
    test_renderer renderer;
    move_assigned.draw(renderer);
    assert(renderer.polygons.size() == 4);
    expect_error<std::out_of_range>([&] { data.remove_figure(4); });
    assert(data.get_size() == 4);
}

static void test_console() {
    scene data;
    std::istringstream input("1\n3\n4\n5\n2\n4,5\n2\n3\n4\n60\n4\n6\n4\n3\n1\n5\n6\n2\n10\n0\n7\n2\n90\n9\n8\n1\n1\n1\n2\n3\n6\n99\n2\nNaN\n0\n");
    std::ostringstream output;
    console interface(data, input, output);
    interface.run();
    assert(data.get_size() == 3);
    assert(near(data.get_figure(0).get_area(), 9.0));
    assert(near(data.get_figure(0).get_angle(), 90.0));
    assert(near_point(data.get_figure(0).get_position(), {10.0, 0.0}));
    assert(output.str().find("Площадь: 6") != std::string::npos);
    assert(output.str().find("Периметр: 12") != std::string::npos);
    assert(output.str().find("*") != std::string::npos);
    assert(output.str().find("Ошибка ввода:") != std::string::npos);
    assert(output.str().find("Объект не найден:") != std::string::npos);
    assert(output.str().find("Работа программы завершена.") != std::string::npos);

    std::istringstream incomplete("2\n5\n");
    std::ostringstream incomplete_output;
    console incomplete_interface(data, incomplete, incomplete_output);
    incomplete_interface.run();
    assert(data.get_size() == 3);
    assert(incomplete_output.str().find("Незаконченная операция отменена") != std::string::npos);
    console_renderer empty;
    std::ostringstream empty_output;
    empty.print(empty_output);
    assert(empty_output.str().find("нет фигур") != std::string::npos);
}

class failing_rectangle : public rectangle {
public:
    static inline int live = 0;
    static inline bool fail = false;

    failing_rectangle() { ++live; }
    failing_rectangle(const failing_rectangle& other) : rectangle(other) { ++live; }
    failing_rectangle(failing_rectangle&& other) noexcept : rectangle(std::move(other)) { ++live; }
    failing_rectangle& operator=(const failing_rectangle&) = default;
    failing_rectangle& operator=(failing_rectangle&&) noexcept = default;
    ~failing_rectangle() override { --live; }

    figure* clone() const override {
        if (fail) {
            throw std::bad_alloc();
        }
        return new failing_rectangle(*this);
    }
};

class failing_renderer : public figure_renderer {
public:
    failing_renderer() = default;
    failing_renderer(const failing_renderer&) = default;
    failing_renderer(failing_renderer&&) noexcept = default;
    failing_renderer& operator=(const failing_renderer&) = default;
    failing_renderer& operator=(failing_renderer&&) noexcept = default;
    ~failing_renderer() override = default;

    void draw_polygon(const point*, std::size_t) override { throw std::bad_alloc(); }
};

static void test_memory() {
    scene data;
    for (std::size_t i = 0; i < 1000; ++i) {
        data.add_figure(rectangle(4.0, 3.0));
    }
    data.add_figure(data.get_figure(0));
    assert(data.get_size() == 1001);
    for (std::size_t i = 0; i < 500; ++i) {
        data.remove_figure(0);
    }
    assert(data.get_size() == 501);
    scene copy(data);
    scene moved;
    moved.add_figure(triangle());
    moved = std::move(copy);
    assert(copy.get_size() == 0);
    copy.add_figure(rhombus());
    assert(copy.get_size() == 1 && moved.get_size() == 501);
    scene& self = moved;
    moved = std::move(self);
    assert(moved.get_size() == 501);
    while (moved.get_size() != 0) {
        moved.remove_figure(moved.get_size() - 1);
    }
    moved.add_figure(trapezoid());
    assert(moved.get_size() == 1);

    {
        failing_rectangle value;
        scene source;
        source.add_figure(rectangle());
        source.add_figure(value);
        assert(failing_rectangle::live == 2);
        scene target;
        target.add_figure(triangle());
        failing_rectangle::fail = true;
        expect_error<std::bad_alloc>([&] { scene rejected(source); });
        expect_error<std::bad_alloc>([&] { target = source; });
        expect_error<std::bad_alloc>([&] { target.add_figure(value); });
        assert(target.get_size() == 1);
        assert(dynamic_cast<const triangle*>(&target.get_figure(0)) != nullptr);
        assert(source.get_size() == 2 && failing_rectangle::live == 2);
        failing_rectangle::fail = false;
    }
    assert(failing_rectangle::live == 0);

    failing_renderer failed;
    expect_error<std::bad_alloc>([&] { rectangle().draw(failed); });

    console_renderer renderer;
    rectangle().draw(renderer);
    triangle().draw(renderer);
    std::ostringstream original;
    renderer.print(original);
    console_renderer copied(renderer);
    console_renderer assigned;
    assigned = renderer;
    console_renderer transferred(std::move(copied));
    console_renderer final_renderer;
    rhombus().draw(final_renderer);
    final_renderer = std::move(assigned);
    std::ostringstream a, b, empty;
    transferred.print(a);
    final_renderer.print(b);
    assigned.print(empty);
    assert(a.str() == original.str() && b.str() == original.str());
    assert(empty.str().find("нет фигур") != std::string::npos);
    trapezoid().draw(renderer);
    std::ostringstream after;
    transferred.print(after);
    assert(after.str() == original.str());
    expect_error<std::invalid_argument>([&] { renderer.draw_polygon(nullptr, 3); });
}

int main() {
    static_assert(std::is_abstract_v<figure>);
    static_assert(std::is_abstract_v<polygon>);
    static_assert(std::has_virtual_destructor_v<figure>);
    static_assert(!std::is_copy_constructible_v<console>);
    triangle t(3.0, 4.0, 5.0);
    rectangle r(4.0, 3.0);
    rhombus d(4.0, 60.0);
    trapezoid z(6.0, 4.0, 3.0, 1.0);
    trapezoid shifted(4.0, 7.0, 3.0, -2.0);
    test_geometry(t, 6.0, 12.0, 3);
    test_geometry(r, 12.0, 14.0, 4);
    test_geometry(d, 8.0 * std::sqrt(3.0), 16.0, 4);
    test_geometry(z, 15.0, 10.0 + 2.0 * std::sqrt(10.0), 4);
    test_geometry(shifted, 16.5, 11.0 + std::sqrt(13.0) + std::sqrt(10.0), 4);
    test_pentagon pentagon;
    test_geometry(pentagon, 10.0, 8.0 + 2.0 * std::sqrt(5.0), 5);
    scene extension;
    extension.add_figure(pentagon);
    test_renderer extension_renderer;
    extension.draw(extension_renderer);
    assert(extension_renderer.polygons.front().size() == 5);
    test_special_members(t);
    test_special_members(r);
    test_special_members(d);
    test_special_members(z);
    expect_error<std::invalid_argument>([] { triangle value(1.0, 2.0, 3.0); });
    expect_error<std::invalid_argument>([] { triangle value(1.0, 1.0, 3.0); });
    expect_error<std::invalid_argument>([] { rectangle value(-1.0, 2.0); });
    expect_error<std::invalid_argument>([] { rectangle value(0.0, 2.0); });
    expect_error<std::invalid_argument>([] { rhombus value(4.0, 0.0); });
    expect_error<std::invalid_argument>([] { rhombus value(4.0, 180.0); });
    expect_error<std::invalid_argument>([] { trapezoid value(4.0, 4.0, 3.0, 1.0); });
    expect_error<std::invalid_argument>([] { trapezoid value(4.0, 2.0, 0.0, 1.0); });
    expect_error<std::invalid_argument>([] { rectangle value(std::numeric_limits<double>::quiet_NaN(), 2.0); });
    const point before = t.get_position();
    expect_error<std::invalid_argument>([&] { t.move(std::numeric_limits<double>::infinity(), 0.0); });
    assert(near_point(before, t.get_position()));
    expect_error<std::invalid_argument>([&] { t.rotate(std::numeric_limits<double>::quiet_NaN()); });
    assert(near(t.get_angle(), 0.0));
    test_scene();
    test_console();
    test_memory();
    std::cout << "PASS: geometry, transformations, Rule of Five, scene, console, invalid inputs, manual memory\n";
}
