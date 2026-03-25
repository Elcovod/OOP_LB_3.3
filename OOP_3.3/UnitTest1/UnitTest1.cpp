#include "pch.h"
#include "CppUnitTest.h"
#include <string>

#include "F:\Project\OOP_3.3\Money.h"
#include "F:\Project\OOP_3.3\MoneyPublic.h"
#include "F:\Project\OOP_3.3\MoneyPrivate.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(MoneyHierarchyTests)
	{
	public:

		TEST_METHOD(Test_Money_Init_NegativeValuesToZero)
		{
			Money m(-5, 200, -10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

			Assert::AreEqual(0, m.getB500(), L"Від'ємна кількість 500 грн має стати 0");
			Assert::AreEqual(200, m.getB200(), L"Додатна кількість 200 грн має зберегтися");
			Assert::AreEqual(0, m.getB100(), L"Від'ємна кількість 100 грн має стати 0");
		}

		TEST_METHOD(Test_Money_ToString_Formatting)
		{
			Money m(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0);

			std::string result = m.toString();

			Assert::AreEqual(std::string("100,05 грн"), result, L"Неправильне форматування суми у рядок");
		}


		TEST_METHOD(Test_MoneyPublic_Addition)
		{
			MoneyPublic m1(1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0);
			MoneyPublic m2(0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0);

			MoneyPublic m3 = m1 + m2;

			Assert::AreEqual(1, m3.getB500(), L"Бракує банкноти 500 грн");
			Assert::AreEqual(1, m3.getB200(), L"Бракує банкноти 200 грн");
			Assert::AreEqual(1, m3.getC50(), L"Бракує монети 50 коп");
			Assert::AreEqual(1, m3.getC25(), L"Бракує монети 25 коп");
			Assert::AreEqual(std::string("700,75 грн"), std::string(m3));
		}

		TEST_METHOD(Test_MoneyPublic_Increment)
		{
			MoneyPublic m1(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

			m1++;

			Assert::AreEqual(1, m1.getC1(), L"Постфіксний інкремент має додавати 1 монету номіналом 1 коп.");
		}


		TEST_METHOD(Test_MoneyPrivate_Subtraction)
		{
			MoneyPrivate m1(0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			MoneyPrivate m2(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

			MoneyPrivate m3 = m1 - m2;

			Assert::AreEqual(std::string("100,00 грн"), std::string(m3), L"Віднімання MoneyPrivate працює неправильно");
		}

		TEST_METHOD(Test_MoneyPrivate_Subtraction_BelowZero)
		{
			MoneyPrivate m1(2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			MoneyPrivate m2(5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

			MoneyPrivate m3 = m1 - m2;

			Assert::AreEqual(std::string("0,00 грн"), std::string(m3), L"Віднімання більшого від меншого має давати 0 купюр/монет");
		}

		TEST_METHOD(Test_MoneyPrivate_Multiplication)
		{
			MoneyPrivate m1(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

			MoneyPrivate m2 = m1 * 2.5;

			Assert::AreEqual(std::string("200,00 грн"), std::string(m2), L"Множення банкнот на дробове число працює неправильно");
		}
	};
}