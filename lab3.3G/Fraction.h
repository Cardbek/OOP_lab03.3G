#pragma once
#include "DigitString.h"

const unsigned short FRAC_BASE = 10000;

// Fraction успадковує DigitString (ціла частина тепер всередині базового класу)
class Fraction : public DigitString {
    unsigned short fracPart;

public:
    Fraction();
    Fraction(const string& iPart, unsigned short fPart);
    Fraction(const Fraction& other);
    virtual ~Fraction() {}

    unsigned short GetFracPart() const { return fracPart; }
    void SetFracPart(unsigned short val);

    operator string() const;

    Fraction& operator=(const Fraction& other);

    // Інкременти та декременти (додають/віднімають 1 від цілої частини)
    Fraction& operator++();
    Fraction operator++(int);
    Fraction& operator--();
    Fraction operator--(int);

    friend Fraction operator+(const Fraction& a, const Fraction& b);
    friend Fraction operator-(const Fraction& a, const Fraction& b);
    friend Fraction operator*(const Fraction& a, const Fraction& b);

    friend bool operator==(const Fraction& a, const Fraction& b);
    friend bool operator!=(const Fraction& a, const Fraction& b);
    friend bool operator>(const Fraction& a, const Fraction& b);
    friend bool operator<(const Fraction& a, const Fraction& b);
    friend bool operator>=(const Fraction& a, const Fraction& b);
    friend bool operator<=(const Fraction& a, const Fraction& b);

    friend ostream& operator<<(ostream& out, const Fraction& obj);
    friend istream& operator>>(istream& in, Fraction& obj);
};