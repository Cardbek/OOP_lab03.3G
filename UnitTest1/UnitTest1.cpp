#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../lab3.3G/Fraction.h"
#include "../lab3.3G/Object.h" 
#include "../lab3.3G/DigitString.h"
#include "../lab3.3G/Fraction.cpp"
#include "../lab3.3G/Object.cpp" 
#include "../lab3.3G/DigitString.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestObjectCounter)
		{
			int initialCount = Object::GetCount();
			{
				Fraction f1("10", 5000);
				Fraction f2("20", 0);
				Assert::AreEqual(initialCount + 2, Object::GetCount());
			}
			Assert::AreEqual(initialCount, Object::GetCount());
		}

		TEST_METHOD(TestDigitStringArithmetic)
		{
			DigitString a("999");
			DigitString b("2");

			DigitString sum = a + b;
			// Assert::AreEqual з рядками найкраще працює через порівняння std::string
			Assert::AreEqual(string("1001"), sum.GetValue());

			DigitString diff = a - b;
			Assert::AreEqual(string("997"), diff.GetValue());

			DigitString mult = a * b;
			Assert::AreEqual(string("1998"), mult.GetValue());
		}

		// 3. Перевірка додавання дробів з переходом розряду
		TEST_METHOD(TestFractionAddition)
		{
			Fraction f1("1", 5000); // 1.5000
			Fraction f2("2", 6000); // 2.6000

			// Очікуємо 1.5000 + 2.6000 = 4.1000
			Fraction result = f1 + f2;

			Assert::AreEqual(string("4"), result.GetValue()); // Перевіряємо цілу частину
			Assert::AreEqual((unsigned short)1000, result.GetFracPart()); // Перевіряємо дробову
		}

		// 4. Перевірка віднімання дробів з "позичанням" розряду
		TEST_METHOD(TestFractionSubtraction)
		{
			Fraction f1("5", 2000); // 5.2000
			Fraction f2("2", 8000); // 2.8000

			// Очікуємо 5.2000 - 2.8000 = 2.4000
			Fraction result = f1 - f2;

			Assert::AreEqual(string("2"), result.GetValue());
			Assert::AreEqual((unsigned short)4000, result.GetFracPart());
		}

		// 5. Перевірка операторів порівняння
		TEST_METHOD(TestFractionComparison)
		{
			Fraction f1("10", 1234);
			Fraction f2("10", 1235);
			Fraction f3("11", 0);

			Assert::IsTrue(f1 < f2);
			Assert::IsTrue(f2 < f3);
			Assert::IsTrue(f1 != f3);
			Assert::IsFalse(f1 > f2);
			Assert::IsTrue(f1 == Fraction("10", 1234));
		}
	};
}