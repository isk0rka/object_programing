#include "student.h"
#include "StudentRegistry.h"
#include <iostream>
#include <string>

static void menu()
{
    std::cout << "\n=== Student Registry (foo bus edition) ===\n"
              << "1. Показать всех\n"
              << "2. Добавить студента\n"
              << "3. Удалить по индексу\n"
              << "4. Фильтр по факультету\n"
              << "5. Фильтр по среднему баллу\n"
              << "6. Сортировать\n"
              << "0. Выход\n"
              << "Выбор: ";
}

int main(int argc, char const *argv[])
{
    StudentRegistry* reg = StudentRegistry::getInstance();

    while (true)
    {
        menu();
        std::string line;
        if (!std::getline(std::cin, line)) { std::cout << "\nEOF. Выходим.\n"; break; }

        int choice = -1;
        try { choice = std::stoi(line); } catch (...) { choice = -1; }

        if (choice == 0) break;

        switch (choice)
        {
            case 1:
                reg->printAll();
                break;
            case 2:
                reg->addStudentInteractive();
                break;
            case 3:
            {
                int idx = -1;
                std::cout << "Индекс: ";
                if (!std::getline(std::cin, line)) break;
                try { idx = std::stoi(line); }
                catch (...) { std::cout << "Это не число (foo bus)." << std::endl; break; }
                reg->removeStudent(idx);
                break;
            }
            case 4:
            {
                std::cout << "Факультет: ";
                if (!std::getline(std::cin, line)) break;
                reg->filterByFaculty(line);
                break;
            }
            case 5:
            {
                double minScore = 0.0;
                std::cout << "Минимальный балл: ";
                if (!std::getline(std::cin, line)) break;
                try { minScore = std::stod(line); }
                catch (...) { std::cout << "Это не число (foo bus)." << std::endl; break; }
                reg->filterByScore(minScore);
                break;
            }
            case 6:
            {
                int f = 0;
                std::cout << "Поле (1-имя, 2-фамилия, 3-факультет, 4-балл): ";
                if (!std::getline(std::cin, line)) break;
                try { f = std::stoi(line); } catch (...) { f = 0; }
                bool asc = true;
                std::cout << "По возрастанию? (1/0): ";
                if (!std::getline(std::cin, line)) break;
                try { asc = (std::stoi(line) != 0); } catch (...) { asc = true; }
                reg->sortBy(f, asc);
                std::cout << "Готово." << std::endl;
                break;
            }
            default:
                std::cout << "Нет такой опции (foo bus)." << std::endl;
        }
    }

    delete reg;
    reg = nullptr;

    return 0;
}