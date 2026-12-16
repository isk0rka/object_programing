#include "console.h"
#include "../model/schoolchild.h"
#include "../model/student.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

console::console(registry& data, std::istream& input, std::ostream& output)
    : data(data), input(input), output(output)
{
}

std::string console::read_line(const std::string& prompt) {
    output << prompt << std::flush;
    std::string value;
    if (!std::getline(input, value)) {
        throw std::ios_base::failure("Не удалось прочитать строку.");
    }
    const auto first = value.find_first_not_of(" \t\r\n\v\f");
    if (first == std::string::npos) {
        return {};
    }
    return value.substr(first, value.find_last_not_of(" \t\r\n\v\f") - first + 1);
}

std::string console::read_required(const std::string& prompt) {
    std::string value = read_line(prompt);
    if (value.empty() || value.find('\0') != std::string::npos) {
        throw std::invalid_argument("Строка не может быть пустой.");
    }
    return value;
}

int console::read_integer(const std::string& prompt, int minimum, int maximum) {
    std::istringstream parser(read_required(prompt));
    int value = 0;
    if (!(parser >> value) || !(parser >> std::ws).eof() ||
        value < minimum || value > maximum) {
        throw std::invalid_argument("Введите целое число от " +
                                    std::to_string(minimum) + " до " +
                                    std::to_string(maximum) + ".");
    }
    return value;
}

void console::print(const learner& value, std::size_t number) const {
    const bool is_student = value.get_kind() == learner_kind::student;
    output << number << ". " << (is_student ? "Студент" : "Школьник")
           << " | ФИО: " << value.get_name()
           << " | Возраст: " << value.get_age()
           << " | " << (is_student ? "Вуз: " : "Школа: ") << value.get_institution()
           << " | " << (is_student ? "Курс: " : "Класс: ") << value.get_level() << '\n';
}

void console::print_all() const {
    if (data.get_size() == 0) {
        output << "Список учащихся пуст.\n";
        return;
    }
    for (std::size_t i = 0; i < data.get_size(); ++i) {
        print(data.get(i), i + 1);
    }
}

void console::print_kind(learner_kind kind) const {
    if (data.count(kind) == 0) {
        output << "Учащиеся выбранной категории не найдены.\n";
        return;
    }
    for (std::size_t i = 0; i < data.get_size(); ++i) {
        const learner& value = data.get(i);
        if (value.get_kind() == kind) {
            print(value, i + 1);
        }
    }
}

bool console::execute(const std::string& command) {
    if (command == "0") {
        output << "Работа программы завершена.\n";
        return false;
    }
    if (command == "1" || command == "2") {
        std::string name = read_required("ФИО: ");
        const int age = read_integer("Возраст: ", 1, 120);
        if (command == "1") {
            std::string school = read_required("Школа: ");
            const int grade = read_integer("Класс (1–11): ", 1, 11);
            data.add(schoolchild(name, age, school, grade));
        } else {
            std::string university = read_required("Вуз: ");
            const int course = read_integer("Курс (1–8): ", 1, 8);
            data.add(student(name, age, university, course));
        }
        output << "Учащийся добавлен.\n";
    } else if (command == "3") {
        print_all();
    } else if (command == "4") {
        print_kind(learner_kind::schoolchild);
    } else if (command == "5") {
        print_kind(learner_kind::student);
    } else if (command == "6") {
        data.sort_by_age();
        output << "Список отсортирован по возрастанию возраста:\n";
        print_all();
    } else if (command == "7") {
        if (data.get_size() == 0) {
            throw std::out_of_range("Список учащихся пуст.");
        }
        const int index = read_integer("Номер учащегося: ", 1,
            static_cast<int>(data.get_size() > 1000000000 ? 1000000000 : data.get_size()));
        data.remove(static_cast<std::size_t>(index - 1));
        output << "Учащийся удалён.\n";
    } else {
        throw std::invalid_argument("Неизвестная команда. Выберите пункт от 0 до 7.");
    }
    return true;
}

void console::run() {
    bool running = true;
    while (running) {
        output << "\n1. Добавить школьника\n2. Добавить студента\n"
               << "3. Показать всех\n4. Показать школьников\n"
               << "5. Показать студентов\n6. Сортировать по возрасту\n"
               << "7. Удалить учащегося\n0. Выход\n";
        try {
            running = execute(read_line("> "));
        } catch (const std::invalid_argument& error) {
            output << "Ошибка ввода: " << error.what() << '\n';
        } catch (const std::out_of_range& error) {
            output << "Объект не найден: " << error.what() << '\n';
        } catch (const std::ios_base::failure&) {
            if (input.eof() && !input.bad()) {
                output << "Ввод завершён. Операция отменена.\n";
                break;
            }
            throw;
        }
    }
}
