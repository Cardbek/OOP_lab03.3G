#pragma once
#include <iostream>
#include <string>
#include "Object.h" // Підключаємо базовий клас

using namespace std;

// Успадковуємо від Object
class DigitString : public Object {
protected: // Змінено на protected, щоб Fraction мав доступ, якщо потрібно
    string value;

    // Допоміжний метод для видалення зайвих нулів спереду
    void RemoveLeadingZeros();

public:
    DigitString();
    DigitString(const string& val);
    DigitString(const DigitString& other);
    virtual ~DigitString() {}

    string GetValue() const { return value; }
    void SetValue(const string& val);

    operator string() const;

    DigitString& operator=(const DigitString& other);
    DigitString& operator++();    // префіксний
    DigitString operator++(int);  // постфіксний
    DigitString& operator--();    // префіксний
    DigitString operator--(int);  // постфіксний

    // Бінарні арифметичні операції
    friend DigitString operator+(const DigitString& a, const DigitString& b);
    friend DigitString operator-(const DigitString& a, const DigitString& b);
    friend DigitString operator*(const DigitString& a, const DigitString& b);
    friend DigitString operator/(const DigitString& a, const DigitString& b);
    friend DigitString operator%(const DigitString& a, const DigitString& b);

    // Операції порівняння
    friend bool operator==(const DigitString& a, const DigitString& b);
    friend bool operator!=(const DigitString& a, const DigitString& b);
    friend bool operator>(const DigitString& a, const DigitString& b);
    friend bool operator<(const DigitString& a, const DigitString& b);
    friend bool operator>=(const DigitString& a, const DigitString& b);
    friend bool operator<=(const DigitString& a, const DigitString& b);

    friend ostream& operator<<(ostream& out, const DigitString& obj);
    friend istream& operator>>(istream& in, DigitString& obj);
};