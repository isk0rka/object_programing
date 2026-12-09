#include "console.h"
#include "console_renderer.h"
#include "../model/triangle/triangle.h"
#include "../model/rectangle/rectangle.h"
#include "../model/rhombus/rhombus.h"
#include "../model/trapezoid/trapezoid.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>

console::console(scene& data, std::istream& input, std::ostream& output)
    : data(data), input(input), output(output)
{
}

std::string console::read_line(const std::string& prompt) {
    output << prompt << std::flush;
    std::string line;
    if (!std::getline(input, line)) {
        throw std::ios_base::failure("Не удалось прочитать строку.");
    }

    const auto first = line.find_first_not_of(" \t\r\n\v\f");
    if (first == std::string::npos) {
        return {};
    }
    return line.substr(first, line.find_last_not_of(" \t\r\n\v\f") - first + 1);
}

double console::read_number(const std::string& prompt) {
    std::string line = read_line(prompt);
    std::replace(line.begin(), line.end(), ',', '.');
    std::istringstream stream(line);
    stream.imbue(std::locale::classic());
    double value = 0.0;

    if (!(stream >> value) || !(stream >> std::ws).eof() || !std::isfinite(value)) {
        throw std::invalid_argument("Введите конечное число.");
    }
    return value;
}

std::size_t console::read_index() {
    if (data.get_size() == 0) {
        throw std::out_of_range("На плоскости нет фигур.");
    }

    std::istringstream stream(read_line("Номер фигуры: "));
    long long number = 0;
    if (!(stream >> number) || !(stream >> std::ws).eof() || number <= 0) {
        throw std::invalid_argument("Введите положительный целый номер.");
    }
    if (static_cast<unsigned long long>(number) > data.get_size()) {
        throw std::out_of_range("Фигура с таким номером не найдена.");
    }
    return static_cast<std::size_t>(number - 1);
}

void console::print_figures() const {
    if (data.get_size() == 0) {
        output << "На плоскости нет фигур.\n";
        return;
    }

    for (std::size_t i = 0; i < data.get_size(); ++i) {
        const figure& value = data.get_figure(i);
        const point position = value.get_position();
        output << i + 1 << ". " << value.get_name()
               << " | Площадь: " << value.get_area()
               << " | Периметр: " << value.get_perimeter()
               << " | Центр: (" << position.x << ", " << position.y << ')'
               << " | Угол: " << value.get_angle() << " град.\n";
    }
}

bool console::execute(const std::string& command) {
    if (command == "0") {
        output << "Работа программы завершена.\n";
        return false;
    }

    if (command == "1") {
        const double a = read_number("Сторона a: ");
        const double b = read_number("Сторона b: ");
        const double c = read_number("Сторона c: ");
        data.add_figure(triangle(a, b, c));
    } else if (command == "2") {
        const double width = read_number("Ширина: ");
        const double height = read_number("Высота: ");
        data.add_figure(rectangle(width, height));
    } else if (command == "3") {
        const double side = read_number("Сторона: ");
        const double angle = read_number("Внутренний угол (градусы): ");
        data.add_figure(rhombus(side, angle));
    } else if (command == "4") {
        const double bottom = read_number("Нижнее основание: ");
        const double top = read_number("Верхнее основание: ");
        const double height = read_number("Высота: ");
        const double offset = read_number("Смещение верхнего основания по X: ");
        data.add_figure(trapezoid(bottom, top, height, offset));
    } else if (command == "5") {
        print_figures();
        return true;
    } else if (command == "6") {
        const std::size_t index = read_index();
        const double dx = read_number("Смещение по X: ");
        const double dy = read_number("Смещение по Y: ");
        data.move_figure(index, dx, dy);
        output << "Фигура перемещена.\n";
        return true;
    } else if (command == "7") {
        const std::size_t index = read_index();
        const double angle = read_number("Угол поворота (градусы): ");
        data.rotate_figure(index, angle);
        output << "Фигура повёрнута.\n";
        return true;
    } else if (command == "8") {
        data.remove_figure(read_index());
        output << "Фигура удалена.\n";
        return true;
    } else if (command == "9") {
        console_renderer renderer;
        data.draw(renderer);
        renderer.print(output);
        return true;
    } else {
        throw std::invalid_argument("Неизвестная команда. Выберите пункт меню от 0 до 9.");
    }

    output << "Фигура добавлена. Номер: " << data.get_size() << '\n';
    return true;
}

void console::run() {
    bool running = true;
    while (running) {
        output << "\n1. Добавить треугольник\n2. Добавить прямоугольник\n"
               << "3. Добавить ромб\n4. Добавить трапецию\n"
               << "5. Показать список фигур\n6. Переместить фигуру\n"
               << "7. Повернуть фигуру\n8. Удалить фигуру\n"
               << "9. Нарисовать плоскость\n0. Выход\n";
        try {
            running = execute(read_line("> "));
        } catch (const std::invalid_argument& error) {
            output << "Ошибка ввода: " << error.what() << '\n';
        } catch (const std::out_of_range& error) {
            output << "Объект не найден: " << error.what() << '\n';
        } catch (const std::ios_base::failure&) {
            if (input.eof() && !input.bad()) {
                output << "Ввод завершён. Незаконченная операция отменена.\n";
                break;
            }
            throw;
        }
    }
}
