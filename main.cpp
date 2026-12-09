#include <iostream>
#include <windows.h>
#include "patient.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Patient object1, object2, object3;
    std::cin >> object1 >> object2 >> object3;

    std::cout << "\n--- Список введених пацієнтів ---\n";
    std::cout << object1 << std::endl << object2 << std::endl << object3 << std::endl;

    return 0;
}