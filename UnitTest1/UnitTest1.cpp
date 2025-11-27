#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10.3/products.h" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		// ТЕСТ 1: Перевірка правильності обчислення загальної вартості
		// (Ціна * Кількість)
		TEST_METHOD(TestTotalValueCalculation)
		{
			Product p;
			p.name = "TestItem";
			p.price = 50.5;
			p.quantity = 4;

			double expectedTotal = 202.0; // 50.5 * 4

			double actualTotal = p.price * p.quantity;

			Assert::AreEqual(expectedTotal, actualTotal, 0.001);
		}

		// ТЕСТ 2: Перевірка логіки сортування за назвою
		// чи правильно працює логіка порівняння рядків, 
		TEST_METHOD(TestSortingByNameLogic)
		{
			Product p1; p1.name = "Banana";
			Product p2; p2.name = "Apple";

			Product arr[2] = { p1, p2 };

			if (arr[0].name > arr[1].name) {
				Product temp = arr[0];
				arr[0] = arr[1];
				arr[1] = temp;
			}

			Assert::AreEqual(string("Apple"), arr[0].name);
			Assert::AreEqual(string("Banana"), arr[1].name);
		}

		// ТЕСТ 3: Перевірка логіки сортування за вартістю
		TEST_METHOD(TestSortingByTotalValueLogic)
		{
			// Arrange
			Product p1;
			p1.price = 100; p1.quantity = 1; 

			Product p2;
			p2.price = 10; p2.quantity = 5; 

			Product arr[2] = { p1, p2 };

			double total1 = arr[0].price * arr[0].quantity;
			double total2 = arr[1].price * arr[1].quantity;

			if (total1 > total2) {
				Product temp = arr[0];
				arr[0] = arr[1];
				arr[1] = temp;
			}

			Assert::AreEqual(50.0, arr[0].price * arr[0].quantity);
			Assert::AreEqual(100.0, arr[1].price * arr[1].quantity);
		}
	};
}