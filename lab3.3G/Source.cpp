#include <iostream>
#include "Fraction.h"
#include "Object.h"

using namespace std;

int main() {
    cout << "=== Constructing Objects ===" << endl;
    Fraction f1("12345678901234567890", 5000);
    Fraction f2;

    cout << "Input 2nd fraction:" << endl;
    cin >> f2;

    cout << "\nf1: " << f1 << endl;
    cout << "f2: " << f2 << endl;

    cout << "\n=== Testing BigInt Arithmetic ===" << endl;
    cout << "f1 + f2 = " << (f1 + f2) << endl;
    cout << "f1 - f2 = " << (f1 - f2) << endl;

    Fraction f3("999999999", 9000);
    Fraction f4("2", 0);
    cout << "\nf3: " << f3 << "\nf4: " << f4 << endl;
    cout << "f3 * f4 = " << (f3 * f4) << endl;

    cout << "\n=== Testing Comparisons ===" << endl;
    if (f1 > f2) cout << "f1 is greater than f2" << endl;
    else cout << "f1 is less than or equal to f2" << endl;

    cout << "\n=== Testing Increment/Decrement ===" << endl;
    Fraction f5("10", 9999);
    cout << "f5: " << f5 << endl;
    cout << "f5++ (postfix): " << f5++ << " | After: " << f5 << endl;
    cout << "--f5 (prefix): " << --f5 << endl;

    cout << "\n=== Testing Arrays ===" << endl;
    Fraction arr[3] = { Fraction("100", 1111), Fraction("200", 2222), Fraction("300", 3333) };
    for (int i = 0; i < 3; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }

    // Перевірка лічильника базового класу
    cout << "\n=== Testing Object Counter ===" << endl;
    cout << "Total Objects currently alive: " << Object::GetCount() << endl;

    return 0;
}