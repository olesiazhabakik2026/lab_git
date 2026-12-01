// Lab_10_1.cpp


#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib>
using namespace std;

enum Specialnist { KOMP_NAUKY, INFORMATYKA, MATEM_EKONOM, FIZ_INFORM, TRUD_NAVCH };

struct Student
{
    string      prizv;              // прізвище
    int         kurs;               // курс (1–6)
    Specialnist spec;               // спеціальність
    int         fizyka;             // оцінка з фізики
    int         matematyka;         // оцінка з математики
    union                           // третя оцінка – залежно від спеціальності:
    {
        int prohramuvannia;         //   «Комп'ютерні науки»
        int chyselni_metody;        //   «Інформатика»
        int pedahohika;             //   усі інші спеціальності
    };
};

int         ReadInt(const string& prompt, const int min, const int max);
string      ReadText(const string& prompt);
Specialnist ReadSpec();
int         Utf8Length(const string& s);
string      PadRight(const string& s, const int width);
string      SpecName(const Specialnist s);
string      SpecShortName(const Specialnist s);
int         ThirdGrade(const Student& s);
void        Create(Student* p, const int N);
void        PrintHeader(const string& title);
void        PrintRow(const int number, const Student& s);
void        PrintFooter();
void        Print(const Student* p, const int N);
bool        IsExcellent(const Student& s);
double      PercentExcellent(const Student* p, const int N);
void        PrintPhysicsFive(const Student* p, const int N);

int main()
{
    int N = ReadInt("Введіть кількість студентів N: ", 1, 999);

    Student* p = new Student[N];

    Create(p, N);
    Print(p, N);

    cout << "Процент студентів, які вчаться на «відмінно»: "
         << fixed << setprecision(2) << PercentExcellent(p, N) << "%" << endl << endl;

    PrintPhysicsFive(p, N);

    delete[] p;
    return 0;
}


// Зчитує ціле число з діапазону [min; max].
// Букви, дробові числа та числа поза діапазоном не приймаються – запит повторюється.
int ReadInt(const string& prompt, const int min, const int max)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))        
        {
            cout << endl;
            exit(0);
        }

        istringstream in(line);
        int  x;
        char rest;
        if (in >> x && !(in >> rest) && x >= min && x <= max)
            return x;                   // у рядку тільки ціле число з потрібного діапазону

        cout << "    Помилка! Введіть ціле число від " << min << " до " << max << "." << endl;
    }
}

// Зчитує непорожній рядок; пробіли на початку і в кінці відкидає
string ReadText(const string& prompt)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
        {
            cout << endl;
            exit(0);
        }

        size_t first = line.find_first_not_of(" \t\r");
        if (first != string::npos)
        {
            size_t last = line.find_last_not_of(" \t\r");
            return line.substr(first, last - first + 1);
        }
        cout << "    Помилка! Рядок не може бути порожнім." << endl;
    }
}

// Вибір спеціальності з переліку
Specialnist ReadSpec()
{
    cout << "    спеціальність:" << endl;
    for (int i = KOMP_NAUKY; i <= TRUD_NAVCH; i++)
        cout << "        " << i << " - " << SpecName((Specialnist)i) << endl;
    return (Specialnist)ReadInt("    ваш вибір (0-4): ", KOMP_NAUKY, TRUD_NAVCH);
}


int Utf8Length(const string& s)
{
    int n = 0;
    for (size_t i = 0; i < s.size(); i++)
        if (((unsigned char)s[i] & 0xC0) != 0x80)
            n++;
    return n;
}

// Доповнює рядок пробілами справа до ширини width символів
string PadRight(const string& s, const int width)
{
    int n = Utf8Length(s);
    if (n >= width)
        return s;
    return s + string(width - n, ' ');
}


string SpecName(const Specialnist s)
{
    const string name[] = { "Комп'ютерні науки", "Інформатика", "Математика та економіка",
                            "Фізика та інформатика", "Трудове навчання" };
    return name[s];
}

string SpecShortName(const Specialnist s)
{
    const string name[] = { "Комп. науки", "Інформатика", "Мат. та екон.",
                            "Фіз. та інф.", "Труд. навч." };
    return name[s];
}

int ThirdGrade(const Student& s)
{
    switch (s.spec)
    {
    case KOMP_NAUKY:
        return s.prohramuvannia;
    case INFORMATYKA:
        return s.chyselni_metody;
    case MATEM_EKONOM:
    case FIZ_INFORM:
    case TRUD_NAVCH:
        return s.pedahohika;
    }
    return 0;
}


void Create(Student* p, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << endl << "Студент № " << i + 1 << ":" << endl;

        p[i].prizv      = ReadText("    прізвище: ");
        p[i].kurs       = ReadInt("    курс (1-6): ", 1, 6);
        p[i].spec       = ReadSpec();
        p[i].fizyka     = ReadInt("    оцінка з фізики (1-5): ", 1, 5);
        p[i].matematyka = ReadInt("    оцінка з математики (1-5): ", 1, 5);

        switch (p[i].spec)              
        {
        case KOMP_NAUKY:
            p[i].prohramuvannia  = ReadInt("    оцінка з програмування (1-5): ", 1, 5);
            break;
        case INFORMATYKA:
            p[i].chyselni_metody = ReadInt("    оцінка з чисельних методів (1-5): ", 1, 5);
            break;
        case MATEM_EKONOM:
        case FIZ_INFORM:
        case TRUD_NAVCH:
            p[i].pedahohika      = ReadInt("    оцінка з педагогіки (1-5): ", 1, 5);
            break;
        }
    }
    cout << endl;
}


void PrintHeader(const string& title)
{
    cout << title << endl;
    cout << string(76, '=') << endl;
    cout << "| " << PadRight("№", 3)
         << " | " << PadRight("Прізвище", 13)
         << " | " << PadRight("Курс", 4)
         << " | " << PadRight("Спеціальність", 13)
         << " | Фіз | Мат | Прг | ЧМ  | Пед |" << endl;
    cout << string(76, '-') << endl;
}


void PrintRow(const int number, const Student& s)
{
    cout << "| " << setw(3) << right << number
         << " | " << PadRight(s.prizv, 13)
         << " | " << setw(3) << right << s.kurs << " "
         << " | " << PadRight(SpecShortName(s.spec), 13)
         << " | " << setw(2) << s.fizyka << " "
         << " | " << setw(2) << s.matematyka << " ";

    switch (s.spec)                     // третя оцінка – лише в одній із трьох клітинок
    {
    case KOMP_NAUKY:
        cout << " | " << setw(2) << s.prohramuvannia << " " << " |     |     |";
        break;
    case INFORMATYKA:
        cout << " |     | " << setw(2) << s.chyselni_metody << " " << " |     |";
        break;
    case MATEM_EKONOM:
    case FIZ_INFORM:
    case TRUD_NAVCH:
        cout << " |     |     | " << setw(2) << s.pedahohika << " " << " |";
        break;
    }
    cout << endl;
}

void PrintFooter()
{
    cout << string(76, '=') << endl;
    cout << "Прг – програмування, ЧМ – чисельні методи, Пед – педагогіка" << endl << endl;
}

void Print(const Student* p, const int N)
{
    PrintHeader("Список студентів");
    for (int i = 0; i < N; i++)
        PrintRow(i + 1, p[i]);
    PrintFooter();
}

bool IsExcellent(const Student& s)
{
    return s.fizyka == 5 && s.matematyka == 5 && ThirdGrade(s) == 5;
}

double PercentExcellent(const Student* p, const int N)
{
    if (N <= 0)
        return 0;

    int k = 0;
    for (int i = 0; i < N; i++)         // послідовний пошук
        if (IsExcellent(p[i]))
            k++;
    return 100.0 * k / N;
}

void PrintPhysicsFive(const Student* p, const int N)
{
    cout << "Прізвища студентів, які отримали з фізики оцінку «5»:" << endl;

    int k = 0;
    for (int i = 0; i < N; i++)         // послідовний пошук
        if (p[i].fizyka == 5)
        {
            k++;
            cout << setw(3) << right << k << ". " << p[i].prizv << endl;
        }

    if (k == 0)
        cout << "    таких студентів немає" << endl;
    cout << endl;
}
