#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_12.9/Lab_12.9.cpp" 
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestEmptyTree)
		{
			Node* root = nullptr;
			int result = countNodesAtLevel(root, 1, 1);

			// Assert::AreEqual(Очікуване_значення, Фактичне_значення, Повідомлення_при_помилці)
			// Літера 'L' перед рядком обов'язкова, бо Visual Studio вимагає wide string (wchar_t)
			Assert::AreEqual(0, result, L"Порожнє дерево має повертати 0 елементів.");
		}

		// Тест 2: Перевірка дерева, яке має лише один корінь
		TEST_METHOD(TestRootOnly)
		{
			Node* root = nullptr;
			insertBST(root, 10); // Додаємо лише 1 елемент

			Assert::AreEqual(1, countNodesAtLevel(root, 1, 1), L"На 1-му рівні має бути 1 елемент (корінь).");
			Assert::AreEqual(0, countNodesAtLevel(root, 1, 2), L"На 2-му рівні не має бути елементів.");

			// Очищаємо пам'ять після тесту
			destroyBranch(root);
		}

		// Тест 3: Перевірка повноцінного дерева на кілька рівнів (Твій варіант 11)
		TEST_METHOD(TestMultipleLevels)
		{
			Node* root = nullptr;

			// Будуємо дерево:
			//       10          <-- Рівень 1 (1 елемент)
			//      /  \
			//     5    15       <-- Рівень 2 (2 елементи)
			//    / \     \
			//   3   7    20     <-- Рівень 3 (3 елементи)

			insertBST(root, 10);
			insertBST(root, 5);
			insertBST(root, 15);
			insertBST(root, 3);
			insertBST(root, 7);
			insertBST(root, 20);

			// Перевіряємо кожен рівень
			Assert::AreEqual(1, countNodesAtLevel(root, 1, 1), L"Помилка на 1-му рівні.");
			Assert::AreEqual(2, countNodesAtLevel(root, 1, 2), L"Помилка на 2-му рівні.");
			Assert::AreEqual(3, countNodesAtLevel(root, 1, 3), L"Помилка на 3-му рівні.");
			Assert::AreEqual(0, countNodesAtLevel(root, 1, 4), L"Помилка на 4-му рівні (має бути порожньо).");

			destroyBranch(root);
		}
	};
}