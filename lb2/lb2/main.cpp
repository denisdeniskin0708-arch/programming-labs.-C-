#include <iostream>
#include <clocale>
#include <windows.h>
#include "Date.h"

int main() {
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "=== Демонстрація роботи конструкторів (Лаба №3) ===\n\n";

    // 1. Конструктор по умолчанию
    Date d1;
    std::cout << "d1 (за замовчуванням): ";
    d1.Display();

    // 2. Конструктор с числами
    Date d2(2024, 2, 28);
    std::cout << "d2 (числами): ";
    d2.Display();

    // 3. Конструктор со строкой
    Date d3("2024.03.05");
    std::cout << "d3 (рядком): ";
    d3.Display();

    // 4. Конструктор копирования
    Date d4(d2);
    std::cout << "d4 (копія d2): ";
    d4.Display();

    std::cout << "\n=== Перевірка операцій ===\n";
    std::cout << "Різниця між d2 та d3: " << d2.daysBetween(d3) << " дн.\n";

    std::cout << "\n=== Завершення програми (виклик деструкторів) ===\n";
    return 0;
}