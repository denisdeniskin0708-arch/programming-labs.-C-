#include "Date.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <Windows.h>

Date::Date() {
    data.year = 2000;
    data.month = 1;
    data.day = 1;
}

Date::Date(unsigned int y, unsigned int m, unsigned int d) {
    if (!Init(y, m, d)) {
        // Если передали неверную дату, ставим дату по умолчанию
        data.year = 2000;
        data.month = 1;
        data.day = 1;
    }
}

Date::Date(const std::string& str) {
    if (!Init(str)) {
        data.year = 2000;
        data.month = 1;
        data.day = 1;
    }
}

Date::Date(const Date& other) {
    data = other.data;
}
Date::~Date() {
    std::cout << "[Деструктор] Об'єкт дати " << toString() << " видалено з пам'яті.\n";
}

bool Date::isLeapYear() const {
    return (data.year % 4 == 0 && data.year % 100 != 0) || (data.year % 400 == 0);
}

int Date::daysInMonth(unsigned int y, unsigned int m) const {
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) {
        return 29;
    }
    return days[m - 1];
}

bool Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    if (m >= 1 && m <= 12 && d >= 1 && d <= (unsigned int)daysInMonth(y, m)) {
        data.year = y;
        data.month = m;
        data.day = d;
        return true;
    }
    std::cout << "Некоректна дата!\n";
    return false;
}

bool Date::Init(const std::string& str) {
    char dot1, dot2;
    unsigned int y, m, d;
    std::stringstream ss(str);
    if ((ss >> y >> dot1 >> m >> dot2 >> d) && dot1 == '.' && dot2 == '.') {
        return Init(y, m, d);
    }
    return false;
}

void Date::Init(const Date& other) {
    data = other.data;
}

void Date::Read() {
    std::string input;
    bool success = false;
    do {
        std::cout << "Введіть дату (наприклад, 2025.05.10 або 25.05.2025): ";
        std::getline(std::cin >> std::ws, input);

        for (char& c : input) {
            if (c == ' ') c = '.';
        }

        success = Init(input);
        if (!success) {
            std::cout << "Некоректний ввід! Спробуйте ще раз.\n";
        }
    } while (!success);
}

std::string Date::toString() const {
    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(4) << data.year << "."
        << std::setfill('0') << std::setw(2) << data.month << "."
        << std::setfill('0') << std::setw(2) << data.day;
    return ss.str();
}

void Date::Display() const {
    std::cout << toString() << std::endl;
}

unsigned int Date::getYear() const { return data.year; }
unsigned int Date::getMonth() const { return data.month; }
unsigned int Date::getDay() const { return data.day; }

void Date::setYear(unsigned int y) { Init(y, data.month, data.day); }
void Date::setMonth(unsigned int m) { Init(data.year, m, data.day); }
void Date::setDay(unsigned int d) { Init(data.year, data.month, d); }

Date Date::addDays(int days) const {
    Date temp = *this;
    while (days > 0) {
        temp.data.day++;
        if (temp.data.day > (unsigned int)temp.daysInMonth(temp.data.year, temp.data.month)) {
            temp.data.day = 1;
            temp.data.month++;
            if (temp.data.month > 12) {
                temp.data.month = 1;
                temp.data.year++;
            }
        }
        days--;
    }
    return temp;
}

Date Date::subtractDays(int days) const {
    Date temp = *this;
    while (days > 0) {
        if (temp.data.day == 1) {
            if (temp.data.month == 1) {
                temp.data.month = 12;
                temp.data.year--;
            }
            else {
                temp.data.month--;
            }
            temp.data.day = temp.daysInMonth(temp.data.year, temp.data.month);
        }
        else {
            temp.data.day--;
        }
        days--;
    }
    return temp;
}

bool Date::isEqual(const Date& other) const {
    return data.year == other.data.year && data.month == other.data.month && data.day == other.data.day;
}

bool Date::isBefore(const Date& other) const {
    if (data.year != other.data.year) return data.year < other.data.year;
    if (data.month != other.data.month) return data.month < other.data.month;
    return data.day < other.data.day;
}

bool Date::isAfter(const Date& other) const {
    return other.isBefore(*this);
}

int Date::daysBetween(const Date& other) const {
    Date d1 = *this;
    Date d2 = other;
    if (d1.isAfter(d2)) {
        std::swap(d1, d2);
    }
    int count = 0;
    while (!d1.isEqual(d2)) {
        d1 = d1.addDays(1);
        count++;
    }
    return count;
    
}

Date Date::operator+(int days) const {
    return addDays(days);
}

Date Date::operator-(int days) const {
    return subtractDays(days);
}

bool Date::operator==(const Date& other) const {
    return isEqual(other);
}

bool Date::operator<(const Date& other) const {
    return isBefore(other);
}