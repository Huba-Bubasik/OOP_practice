#include <iostream>
#include "patient.h"

int main() {
    Patient p1;
    p1.displayInfo();

    Patient p2(101, "Коваленко", "Олександр", "Ігорович",
               "м. Тернопіль, вул. Руська, 15", "+380671234567",
               4589, "Гострий бронхіт");
    p2.displayInfo();

    Patient p3(p2);
    p3.setId(102);
    p3.displayInfo();

    return 0;
}