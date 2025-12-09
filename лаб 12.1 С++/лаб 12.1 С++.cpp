#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h> 
using namespace std;

void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary); // Відкриття файлу для запису в бінарному режимі
    if (!fout) {
        cerr << "Помилка відкриття файлу для запису!" << endl;
        return;
    }

    char ch;
    string s;
    do
    {
        cin.get(); 
        cin.sync();
        cout << "Введiть рядок тексту: ";
        getline(cin, s); // Введення рядка

        // Посимвольний запис у бінарний файл
        for (unsigned i = 0; i < s.length(); i++)
        {
            fout.write((char*)&s[i], sizeof(s[i]));
        }

        // Додаємо пробіл або новий рядок для розділення введених блоків
        char space = '\n';
        fout.write((char*)&space, sizeof(char));

        cout << "Продовжити введення? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    fout.close();
    cout << endl;
}

// Функція для виведення вмісту бінарного файлу на екран
void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary); // Відкриття для зчитування
    if (!fin) {
        cerr << "Файл не знайдено!" << endl;
        return;
    }

    cout << "Вмiст файлу \"" << fname << "\":" << endl;
    char c;
    // Зчитуємо по одному символу, поки файл не закінчиться
    while (fin.read((char*)&c, sizeof(c)))
    {
        cout << c;
    }
    cout << endl << endl;
    fin.close();
}

// Функція для опрацювання файлу 
void ProcessBIN(char* fname, char* gname)
{
    ifstream f(fname, ios::binary); // Вхідний файл
    ofstream g(gname, ios::binary); // Результуючий файл

    if (!f || !g) {
        cerr << "Помилка роботи з файлами!" << endl;
        return;
    }

    const char* targetWord = "інформатика"; // Еталонне слово
    char c;

    // Скануємо вхідний файл по одному символу
    while (f.read((char*)&c, sizeof(c)))
    {
        // Перевіряємо, чи входить прочитаний символ 'c' у слово "інформатика"
        bool found = false;
        for (int i = 0; targetWord[i] != '\0'; i++)
        {
            if (c == targetWord[i])
            {
                found = true;
                break;
            }
        }

        // Якщо символ знайдено, записуємо у вихідний файл
        if (found)
        {
            g.write((char*)&c, sizeof(c));
        }
    }

    f.close();
    g.close();
    cout << "Опрацювання завершено. Результат записано у " << gname << endl;
}
#ifndef UNIT_TESTING
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    char gname[100];

    // 1. Введення імені вхідного файлу
    cout << "Введiть iм'я вхiдного файлу (наприклад, in.dat): ";
    cin >> fname;

    CreateBIN(fname);
    PrintBIN(fname);

    cout << "Введiть iм'я результуючого файлу (наприклад, out.dat): ";
    cin >> gname;

    ProcessBIN(fname, gname);
    PrintBIN(gname);

    return 0;
}
#endif