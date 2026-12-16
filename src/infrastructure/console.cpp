#include "console.h"

#include <cmath>
#include <locale>
#include <istream>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <vector>

console::console(array_service& data, std::istream& input, std::ostream& output)
    : data(data), input(input), output(output) {}

std::string console::read_line(const std::string& prompt) {
    output << prompt;
    std::string line;
    if (!std::getline(input, line)) {
        throw std::runtime_error("Ввод завершён.");
    }
    return line;
}

double console::read_number(const std::string& prompt) {
    std::string line = read_line(prompt);
    for (char& symbol : line) {
        if (symbol == ',') {
            symbol = '.';
        }
    }
    std::istringstream parser(line);
    parser.imbue(std::locale::classic());
    double number = 0.0;
    if (!(parser >> number)) {
        throw std::invalid_argument("Необходимо ввести конечное вещественное число.");
    }
    parser >> std::ws;
    if (!parser.eof() || !std::isfinite(number)) {
        throw std::invalid_argument("Необходимо ввести конечное вещественное число.");
    }
    return number;
}

std::size_t console::read_size() {
    const auto line = read_line("Количество элементов N (1..100000): ");
    std::istringstream parser(line);
    unsigned long long size = 0;
    if (!(parser >> size)) {
        throw std::invalid_argument("Необходимо ввести целое положительное N.");
    }
    parser >> std::ws;
    if (!parser.eof() || size < 1 || size > 100000) {
        throw std::invalid_argument("N должно быть целым числом от 1 до 100000.");
    }
    return static_cast<std::size_t>(size);
}

std::pair<double, double> console::read_range() {
    const double a = read_number("Нижняя граница a: ");
    const double b = read_number("Верхняя граница b: ");
    if (a > b) {
        throw std::invalid_argument("Нижняя граница не может быть больше верхней.");
    }
    return {a, b};
}

void console::input_array() {
    const auto size = read_size();
    std::vector<double> values;
    values.reserve(size);
    for (std::size_t i = 0; i < size; ++i) {
        values.push_back(read_number("Элемент " + std::to_string(i + 1) + ": "));
    }
    data.set_values(std::move(values));
    output << "Массив сохранён.\n";
}

void console::print_array() const {
    if (!data.has_values()) {
        output << "Массив ещё не задан.\n";
        return;
    }
    output << "Массив: [";
    const auto& values = data.get_values();
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i != 0) {
            output << ", ";
        }
        output << values[i];
    }
    output << "]\n";
}

void console::execute(int command) {
    if (command == 10) {
        input_array();
        return;
    }
    if (command == 11) {
        print_array();
        return;
    }
    if (command < 1 || command > 9) {
        throw std::invalid_argument("Неизвестный номер операции.");
    }
    if (!data.has_values()) {
        throw std::logic_error("Сначала введите массив (команда 10).");
    }
    switch (command) {
        case 1:
            output << "Номер максимального по модулю: " << data.max_abs_index() + 1 << '\n';
            output << "Номер минимального по модулю: " << data.min_abs_index() + 1 << '\n';
            break;
        case 2: {
            const auto [a, b] = read_range();
            const double sum = data.sum_abs_after_first_negative();
            data.compress(a, b);
            output << "Сумма модулей после первого отрицательного: " << sum << '\n';
            print_array();
            break;
        }
        case 3: {
            const auto [a, b] = read_range();
            const double sum = data.sum_after_first_positive();
            data.partition_by_integer_part(a, b);
            output << "Сумма после первого положительного: " << sum << '\n';
            print_array();
            break;
        }
        case 4: {
            const auto [a, b] = read_range();
            output << "Количество элементов в интервале: " << data.count_in_range(a, b) << '\n';
            break;
        }
        case 5:
            output << "Сумма после максимального элемента: " << data.sum_after_max() << '\n';
            data.sort_by_abs_desc();
            print_array();
            break;
        case 6:
            output << "Количество нулевых элементов: " << data.count_zero() << '\n';
            break;
        case 7:
            output << "Сумма после минимального элемента: " << data.sum_after_min() << '\n';
            data.sort_by_abs_asc();
            print_array();
            break;
        case 8:
            output << "Количество элементов больше C: " << data.count_greater(read_number("Значение C: ")) << '\n';
            break;
        case 9:
            output << "Произведение после максимального по модулю: " << data.product_after_max_abs() << '\n';
            break;
        default:
            break;
    }
}

void console::run() {
    output << "Лабораторная работа 5. Операции над вещественным массивом.\n";
    while (true) {
        output << "\n1 - Номера max/min по модулю\n"
               << "2 - Сумма модулей и сжатие\n"
               << "3 - Сумма и перестановка по целой части\n"
               << "4 - Количество в диапазоне\n"
               << "5 - Сумма после максимума и сортировка по убыванию модуля\n"
               << "6 - Количество нулей\n"
               << "7 - Сумма после минимума и сортировка по возрастанию модуля\n"
               << "8 - Количество элементов больше C\n"
               << "9 - Произведение после максимума по модулю\n"
               << "10 - Ввести или заменить массив\n"
               << "11 - Показать массив\n"
               << "0 - Выход\n";
        try {
            const double selected = read_number("Команда: ");
            if (selected < 0 || selected > 11 || std::trunc(selected) != selected) {
                throw std::invalid_argument("Введите целый номер команды от 0 до 11.");
            }
            const int command = static_cast<int>(selected);
            if (command == 0) {
                break;
            }
            execute(command);
        } catch (const std::runtime_error& error) {
            if (std::string(error.what()) == "Ввод завершён.") {
                output << "Ввод завершён.\n";
                break;
            }
            output << "Ошибка: " << error.what() << '\n';
        } catch (const std::exception& error) {
            output << "Ошибка: " << error.what() << '\n';
        }
    }
    output << "Работа программы завершена.\n";
}
