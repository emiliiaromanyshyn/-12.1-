#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include <cstdio>

// Цей дефайн "вимикає" main у підключеному файлі, щоб не було помилок
#define UNIT_TESTING
// ВКАЖІТЬ ТУТ ПРАВИЛЬНИЙ ШЛЯХ ДО ВАШОГО ФАЙЛУ .cpp
#include "../лаб 12.1 С++/лаб 12.1 С++.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest121
{
	TEST_CLASS(UnitTest121)
	{
	public:

		// Допоміжна функція для зчитування вмісту файлу в рядок (для перевірки)
		string ReadFileContent(const char* filename)
		{
			ifstream f(filename, ios::binary);
			string content = "";
			char c;
			while (f.read((char*)&c, sizeof(c))) {
				content += c;
			}
			f.close();
			return content;
		}

		// Тест 1: Перевірка слова, де є букви, що входять і не входять в "інформатика"
		TEST_METHOD(TestMixedContent)
		{
			char inFile[] = "test_in_1.dat";
			char outFile[] = "test_out_1.dat";

			// Слово "математика": 
			string inputData = "математика";
			string expectedData = "матматика"; // без букви 'е'

			// Створюємо вхідний файл вручну
			ofstream f(inFile, ios::binary);
			for (char c : inputData) {
				f.write(&c, sizeof(char));
			}
			f.close();

			// Act (Дія)
			ProcessBIN(inFile, outFile);

			// Assert (Перевірка)
			string actualData = ReadFileContent(outFile);
			Assert::AreEqual(expectedData, actualData);

			// Очистка
			remove(inFile);
			remove(outFile);
		}

		// Тест 2: Слово повністю складається з дозволених букв
		TEST_METHOD(TestAllAllowed)
		{
			char inFile[] = "test_in_2.dat";
			char outFile[] = "test_out_2.dat";

			string inputData = "кіт"; // к, і, т - усі є в "інформатика"
			string expectedData = "кіт";

			ofstream f(inFile, ios::binary);
			for (char c : inputData) {
				f.write(&c, sizeof(char));
			}
			f.close();

			ProcessBIN(inFile, outFile);

			string actualData = ReadFileContent(outFile);
			Assert::AreEqual(expectedData, actualData);

			remove(inFile);
			remove(outFile);
		}

		// Тест 3: Жодна буква не підходить
		TEST_METHOD(TestNoneAllowed)
		{
			char inFile[] = "test_in_3.dat";
			char outFile[] = "test_out_3.dat";

			string inputData = "щука"; 
			string inputData2 = "бджл";
			string expectedData = ""; 

			ofstream f(inFile, ios::binary);
			for (char c : inputData2) {
				f.write(&c, sizeof(char));
			}
			f.close();

			ProcessBIN(inFile, outFile);

			string actualData = ReadFileContent(outFile);
			Assert::AreEqual(expectedData, actualData);

			remove(inFile);
			remove(outFile);
		}
	};
}