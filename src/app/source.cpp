#include "registry.h"
#include "../infrastructure/console.h"
#include "../model/schoolchild.h"
#include "../model/student.h"

#include <exception>
#include <iostream>

int main() {
    try {
        registry data;
        data.add(schoolchild("Иванов Иван", 15, "Школа № 1", 9));
        data.add(student("Петров Пётр", 20, "МарГУ", 2));
        data.add(schoolchild("Сидорова Анна", 12, "Школа № 2", 6));
        data.add(student("Смирнова Мария", 18, "МарГУ", 1));

        console interface(data, std::cin, std::cout);
        interface.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Критическая ошибка: " << error.what() << '\n';
        return 1;
    }
}
