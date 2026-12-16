#include "array_service.h"
#include "../infrastructure/console.h"
#include "../model/array_operations.h"

#include <exception>
#include <iostream>
#include <memory>

int main() {
    try {
        array_service data(std::make_unique<standard_array_operations>());
        console interface(data, std::cin, std::cout);
        interface.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Критическая ошибка: " << error.what() << '\n';
        return 1;
    }
}
