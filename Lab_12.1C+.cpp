#include <iostream>
#include <fstream>
using namespace std;

// Створення файлу цілих чисел, які вводяться з клавіатури
void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary);          // відкрили файл для запису
    if (!fout) {
        cout << "Cannot open file " << fname << endl;
        return;
    }
    char ch;
    do {
        int x;
        cout << "enter integer: ";
        cin >> x;
        fout.write((char*)&x, sizeof(x));       // записали число у файл
        cout << "continue? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

// Перевірка: чи може число бути значенням cos x, тобто чи -1 <= x <= 1
bool IsCosValue(int x)
{
    return x >= -1 && x <= 1;
}

// Переписування з файлу f у файл g компонентів, які можуть бути значеннями cos x
void ProcessBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);             // відкрили файл для зчитування
    ofstream g(gname, ios::binary);             // відкрили файл для запису
    if (!f || !g) {
        cout << "Cannot open file" << endl;
        return;
    }
    int x;                                      // прочитаний компонент
    while (f.read((char*)&x, sizeof(x)))        // поки можна прочитати число
        if (IsCosValue(x))
            g.write((char*)&x, sizeof(x));      // записуємо його у файл g
}

// Виведення вмісту файлу на екран
void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);           // відкрили файл для зчитування
    if (!fin) {
        cout << "Cannot open file " << fname << endl;
        return;
    }
    int x;
    while (fin.read((char*)&x, sizeof(x)))
        cout << x << " ";
    cout << endl;
}

int main()
{
    char fname[100], gname[100];

    cout << "enter file name 1: "; cin >> fname;
    CreateBIN(fname);                           // сформували файл f
    cout << "File 1:" << endl;
    PrintBIN(fname);

    cout << "enter file name 2: "; cin >> gname;
    ProcessBIN(fname, gname);                   // переписали потрібні компоненти
    cout << "File 2 (possible values of cos x):" << endl;
    PrintBIN(gname);                            // вивели результуючий файл

    return 0;
}