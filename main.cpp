#include <iostream>
#include <windows.h>
#include "patient.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Patient object1, object2, object3;
    std::cin >> object1 >> object2 >> object3;

    std::cout << "\n--- Введені пацієнти ---\n";
    std::cout << object1 << std::endl << object2 << std::endl << object3 << std::endl;

    std::cout << "\n--- Перевірка оператора == ---\n";
    if (object1 == object2) {
        std::cout << "object1 та object2 однакові.\n";
    } else {
        std::cout << "object1 та object2 різні.\n";
    }

    Patient object4 = object1;
    if (object1 == object4) {
        std::cout << "object1 та object4 (копія) однакові.\n";
    }

    return 0;
}