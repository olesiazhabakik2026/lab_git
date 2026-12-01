#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>


using namespace std;


// Виведення вмісту файлу на екран
void PrintTXT(const char* fname)
{
   ifstream fin(fname);                // відкрили файл для зчитування
   string s;                           // прочитаний рядок
   while (getline(fin, s))             // поки можна прочитати рядок
       cout << s << endl;              // виводимо його на екран
   cout << endl;
}


// Обчислює, скільки разів підрядок pattern трапляється в рядку line
int CountInLine(const string& line, const string& pattern)
{
   int k = 0;                          // кількість входжень
   size_t pos = line.find(pattern);    // шукаємо перше входження
   while (pos != string::npos)         // поки входження знаходяться
   {
       k++;
       pos = line.find(pattern, pos + 1);  // шукаємо наступне
   }
   return k;
}


// Обчислює кількість пар символів «кома, тире» (s[i][j] = ',', s[i][j+1] = тире)
// у файлі fname. Кількість повертається через параметр count.
// Результат функції: true – файл відкрито, false – файл не вдалося відкрити.
bool CountCommaDash(const char* fname, int& count)
{
   ifstream fin(fname);                // відкрили файл для зчитування
   if (!fin.is_open())
       return false;


   // Можливі варіанти «кома + тире»: дефіс, коротке тире, довге тире (UTF-8),
   // а також тире в кодуванні Windows-1251
   const string patterns[] = {
       ",-",
       ",\xE2\x80\x93",                // кома + «–»
       ",\xE2\x80\x94",                // кома + «—»
       ",\x96",                        // кома + «–» (Windows-1251)
       ",\x97"                         // кома + «—» (Windows-1251)
   };


   count = 0;
   string s;                           // прочитаний рядок
   while (getline(fin, s))             // поки можна прочитати рядок
       for (const string& p : patterns)
           count += CountInLine(s, p); // кома і тире мають бути в одному рядку поруч
   return true;
}


int main()
{
   char fname[100];                    // ім'я файлу
   cout << "enter file name: ";
   cin.getline(fname, sizeof(fname));


   int count;
   if (!CountCommaDash(fname, count))
   {
       cout << "Не вдалося відкрити файл " << fname << endl;
       return 1;
   }


   cout << endl << "Вміст файлу:" << endl;
   PrintTXT(fname);


   if (count > 0)
       cout << "Так, у файлі є кома, після якої йде тире. Кількість таких пар: "
            << count << endl;
   else
       cout << "Ні, у файлі немає коми, після якої йде тире." << endl;


   return 0;
}
