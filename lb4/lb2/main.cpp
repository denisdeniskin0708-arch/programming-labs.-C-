#include <iostream>
#include <clocale>
#include <windows.h>
#include "Date.h"

int main() {
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "=== Демонстрація перевантаження операцій (Лаба №4) ===\n\n";

    Date d1(2024, 2, 28);
    Date d2("2024.03.05");
    Date d3(d1);

    std::cout << "d1: "; d1.Display();
    std::cout << "d2: "; d2.Display();
    std::cout << "d3: "; d3.Display();

    Date plusDate = d1 + 3;
    std::cout << "\nd1 + 3 дні: ";
    plusDate.Display();

    Date minusDate = d1 - 10;
    std::cout << "d1 - 10 днів: ";
    minusDate.Display();

    std::cout << "\nd1 == d2? " << (d1 == d2 ? "Так" : "Ні") << std::endl;
    std::cout << "d1 == d3? " << (d1 == d3 ? "Так" : "Ні") << std::endl;

    std::cout << "d1 < d2?  " << (d1 < d2 ? "Так" : "Ні") << std::endl;
    std::cout << "d2 < d1?  " << (d2 < d1 ? "Так" : "Ні") << std::endl;

    std::cout << "\n=== Завершення програми ===\n";
    return 0;
}