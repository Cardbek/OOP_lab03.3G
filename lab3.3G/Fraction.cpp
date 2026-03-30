#include "Fraction.h"
#include <sstream>
#include <iomanip>

// Викликаємо конструктор базового класу DigitString
Fraction::Fraction() : DigitString("0"), fracPart(0) {}

Fraction::Fraction(const string& iPart, unsigned short fPart) : DigitString(iPart) {
    SetFracPart(fPart);
}

Fraction::Fraction(const Fraction& other) : DigitString(other), fracPart(other.fracPart) {}

void Fraction::SetFracPart(unsigned short val) { fracPart = val % FRAC_BASE; }

Fraction::operator string() const {
    stringstream ss;
    // this->value доступне, бо воно protected в DigitString
    ss << this->value << "." << setfill('0') << setw(4) << fracPart;
    return ss.str();
}

Fraction& Fraction::operator=(const Fraction& other) {
    if (this != &other) {
        DigitString::operator=(other); // Виклик оператора присвоєння базового класу
        fracPart = other.fracPart;
    }
    return *this;
}

Fraction& Fraction::operator++() {
    DigitString::operator++(); // Збільшуємо цілу частину
    return *this;
}

Fraction Fraction::operator++(int) {
    Fraction temp = *this;
    ++(*this);
    return temp;
}

Fraction& Fraction::operator--() {
    DigitString::operator--(); // Зменшуємо цілу частину
    return *this;
}

Fraction Fraction::operator--(int) {
    Fraction temp = *this;
    --(*this);
    return temp;
}

Fraction operator+(const Fraction& a, const Fraction& b) {
    unsigned int sumFrac = a.fracPart + b.fracPart;
    // Використовуємо оператор додавання базового класу
    DigitString sumInt = static_cast<const DigitString&>(a) + static_cast<const DigitString&>(b);

    if (sumFrac >= FRAC_BASE) {
        sumFrac -= FRAC_BASE;
        sumInt = sumInt + DigitString("1");
    }
    return Fraction(sumInt.GetValue(), sumFrac);
}

Fraction operator-(const Fraction& a, const Fraction& b) {
    if (a < b) return Fraction("0", 0);

    DigitString diffInt;
    unsigned short diffFrac;

    if (a.fracPart < b.fracPart) {
        diffFrac = a.fracPart + FRAC_BASE - b.fracPart;
        // Віднімаємо коректно: спочатку позначаємо "позику"
        DigitString borrowed = static_cast<const DigitString&>(a) - DigitString("1");
        diffInt = borrowed - static_cast<const DigitString&>(b);
    }
    else {
        diffFrac = a.fracPart - b.fracPart;
        diffInt = static_cast<const DigitString&>(a) - static_cast<const DigitString&>(b);
    }
    return Fraction(diffInt.GetValue(), diffFrac);
}

Fraction operator*(const Fraction& a, const Fraction& b) {
    DigitString numA = static_cast<const DigitString&>(a) * DigitString(to_string(FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = static_cast<const DigitString&>(b) * DigitString(to_string(FRAC_BASE)) + DigitString(to_string(b.fracPart));

    DigitString product = numA * numB;

    DigitString newIntPart = product / DigitString(to_string(FRAC_BASE * FRAC_BASE));
    DigitString newFracStr = (product / DigitString(to_string(FRAC_BASE))) % DigitString(to_string(FRAC_BASE));

    return Fraction(newIntPart.GetValue(), stoi(newFracStr.GetValue()));
}

bool operator==(const Fraction& a, const Fraction& b) {
    return static_cast<const DigitString&>(a) == static_cast<const DigitString&>(b) && a.fracPart == b.fracPart;
}
bool operator!=(const Fraction& a, const Fraction& b) { return !(a == b); }

bool operator>(const Fraction& a, const Fraction& b) {
    if (static_cast<const DigitString&>(a) > static_cast<const DigitString&>(b)) return true;
    if (static_cast<const DigitString&>(a) < static_cast<const DigitString&>(b)) return false;
    return a.fracPart > b.fracPart;
}

bool operator<(const Fraction& a, const Fraction& b) { return b > a; }
bool operator>=(const Fraction& a, const Fraction& b) { return !(a < b); }
bool operator<=(const Fraction& a, const Fraction& b) { return !(a > b); }

ostream& operator<<(ostream& out, const Fraction& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, Fraction& obj) {
    string iStr;
    unsigned short fVal;
    cout << " Integer part: "; in >> iStr;
    cout << " Fractional part (0-9999): "; in >> fVal;

    obj.SetValue(iStr); // Метод успадкований від DigitString
    obj.SetFracPart(fVal);
    return in;
}