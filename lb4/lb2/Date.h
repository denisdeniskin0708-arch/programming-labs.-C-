#pragma once
#include <string>

class Date {
private:
    struct DateStruct {
        unsigned int year;
        unsigned int month;
        unsigned int day;
    } data;

    int daysInMonth(unsigned int y, unsigned int m) const;

public:
  
    Date();                                              
    Date(unsigned int y, unsigned int m, unsigned int d); 
    Date(const std::string& str);                         
    Date(const Date& other);                             
    ~Date();                                             

    // === Методы из ЛАБЫ №2 ===
    bool Init(unsigned int y, unsigned int m, unsigned int d);
    bool Init(const std::string& str);
    void Init(const Date& other);

    void Read();
    void Display() const;
    std::string toString() const;

    bool isLeapYear() const;

    unsigned int getYear() const;
    unsigned int getMonth() const;
    unsigned int getDay() const;
    void setYear(unsigned int y);
    void setMonth(unsigned int m);
    void setDay(unsigned int d);

    Date addDays(int days) const;
    Date subtractDays(int days) const;

    bool isEqual(const Date& other) const;
    bool isBefore(const Date& other) const;
    bool isAfter(const Date& other) const;

    int daysBetween(const Date& other) const;

    Date operator+(int days) const;
    Date operator-(int days) const;
    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const; 
};
