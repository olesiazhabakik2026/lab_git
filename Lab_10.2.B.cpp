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
string      NextChar(const string& s, size_t& i);
int         LetterIndex(const string& ch);
bool        UkrLess(const string& a, const string& b);
string      SpecName(const Specialnist s);
string      SpecShortName(const Specialnist s);
int         ThirdGrade(const Student& s);
void        Create(Student* p, const int N);
void        PrintHeader(const string& title);
void        PrintRow(const int number, const Student& s);
void        PrintFooter();
void        Print(const Student* p, const int N);
bool        StudentLess(const Student& a, const Student& b);
void        Sort(Student* p, const int N);
bool        IsSorted(const Student* p, const int N);
int*        IndexSort(const Student* p, const int N);
void        PrintIndexSorted(const Student* p, const int* I, const int N);
int         BinSearch(const Student* p, const int N, const Specialnist spec,
                      const int matematyka, const string& prizv);

int main()
{
    int      N = 0;                 // кількість студентів
    Student* p = nullptr;           // динамічний масив студентів

    int menuItem;
    do {
        cout << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - введення даних з клавіатури" << endl;
        cout << " [2] - вивід даних на екран" << endl;
        cout << " [3] - фізичне впорядкування даних" << endl;
        cout << " [4] - індексне впорядкування та вивід даних" << endl;
        cout << " [5] - бінарний пошук студента за спеціальністю," << endl;
        cout << "       оцінкою з математики та прізвищем" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 5);
        cout << endl;

        if (menuItem >= 2 && N == 0)
        {
            cout << "Даних ще немає – спочатку виберіть пункт [1]." << endl;
            continue;
        }

        switch (menuItem)
        {
        case 1:
            delete[] p;                                     // попередні дані більше не потрібні
            N = ReadInt("Введіть кількість студентів N: ", 1, 999);
            p = new Student[N];
            Create(p, N);
            break;

        case 2:
            Print(p, N);
            break;

        case 3:
            Sort(p, N);
            cout << "Масив фізично впорядковано." << endl << endl;
            Print(p, N);
            break;

        case 4:
        {
            int* I = IndexSort(p, N);                       // сам масив p не змінюється
            PrintIndexSorted(p, I, N);
            delete[] I;
            break;
        }

        case 5:
        {
            if (!IsSorted(p, N))                            // бінарний пошук – лише у впорядкованому масиві
            {
                cout << "Масив не впорядкований – бінарний пошук неможливий." << endl
                     << "Спочатку виконайте фізичне впорядкування (пункт [3])." << endl;
                break;
            }

            cout << "Введіть ключі пошуку:" << endl;
            Specialnist spec       = ReadSpec();
            int         matematyka = ReadInt("    оцінка з математики (1-5): ", 1, 5);
            string      prizv      = ReadText("    прізвище: ");
            cout << endl;

            int found = BinSearch(p, N, spec, matematyka, prizv);
            if (found != -1)
                cout << "Так, такий студент є: рядок № " << found + 1 << " таблиці." << endl;
            else
                cout << "Студента з такими даними не знайдено." << endl;
            break;
        }

        case 0:
            break;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}

// ---------------------------------------------------------------------------
// Ввід з контролем помилок
// ---------------------------------------------------------------------------

// Зчитує ціле число з діапазону [min; max].
// Букви, дробові числа та числа поза діапазоном не приймаються – запит повторюється.
int ReadInt(const string& prompt, const int min, const int max)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))        // ввід закрито (Ctrl+D) – завершуємо програму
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

string NextChar(const string& s, size_t& i)
{
    size_t start = i;
    i++;
    while (i < s.size() && ((unsigned char)s[i] & 0xC0) == 0x80)
        i++;
    return s.substr(start, i - start);
}

int LetterIndex(const string& ch)
{
    const string abc = "АаБбВвГгҐґДдЕеЄєЖжЗзИиІіЇїЙйКкЛлМмНнОоПпРрСсТтУуФфХхЦцЧчШшЩщЬьЮюЯя";
    if (ch.size() != 2)                 // кожна літера абетки в UTF-8 займає 2 байти
        return -1;
    size_t pos = abc.find(ch);
    if (pos == string::npos)
        return -1;
    return (int)(pos / 2);
}

bool UkrLess(const string& a, const string& b)
{
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size())
    {
        string ca = NextChar(a, i);
        string cb = NextChar(b, j);
        if (ca == cb)
            continue;                   // символи однакові – дивимося наступні

        int ia = LetterIndex(ca);
        int ib = LetterIndex(cb);
        if (ia >= 0 && ib >= 0)         // обидва символи – українські літери
            return ia < ib;
        if (ia < 0 && ib < 0)           // обидва – інші символи (латиниця, цифри, апостроф...)
            return ca < cb;
        return ia < 0;                  // інші символи стоять перед літерами
    }
    return i == a.size() && j < b.size();   // рядок a закінчився раніше – він менший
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

        switch (p[i].spec)              // заповнюємо потрібне поле об'єднання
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


bool StudentLess(const Student& a, const Student& b)
{
    string specA = SpecName(a.spec);
    string specB = SpecName(b.spec);
    if (specA != specB)
        return UkrLess(specA, specB);
    if (a.matematyka != b.matematyka)
        return a.matematyka < b.matematyka;
    return UkrLess(a.prizv, b.prizv);
}

void Sort(Student* p, const int N)
{
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
            if (StudentLess(p[i1 + 1], p[i1]))      // сусідні елементи стоять не в тому порядку
            {
                Student tmp = p[i1];
                p[i1]       = p[i1 + 1];
                p[i1 + 1]   = tmp;
            }
}

bool IsSorted(const Student* p, const int N)
{
    for (int i = 0; i < N - 1; i++)
        if (StudentLess(p[i + 1], p[i]))
            return false;
    return true;
}

int* IndexSort(const Student* p, const int N)
{
    int* I = new int[N];                // створили індексний масив
    for (int i = 0; i < N; i++)
        I[i] = i;                       // заповнили його початковими даними

    for (int i = 1; i < N; i++)         // впорядковуємо масив індексів
    {
        int value = I[i];
        int j;
        for (j = i - 1; j >= 0 && StudentLess(p[value], p[I[j]]); j--)
            I[j + 1] = I[j];
        I[j + 1] = value;
    }
    return I;
}

// Вивід масиву в порядку, який задає індексний масив I
void PrintIndexSorted(const Student* p, const int* I, const int N)
{
    PrintHeader("Список студентів (індексне впорядкування)");
    for (int i = 0; i < N; i++)
        PrintRow(i + 1, p[I[i]]);       // замість p[i] – p[I[i]]
    PrintFooter();
}

// 3) Бінарний пошук у фізично впорядкованому масиві.
// Повертає індекс знайденого студента або -1, якщо такого немає.
int BinSearch(const Student* p, const int N, const Specialnist spec,
              const int matematyka, const string& prizv)
{
    Student key = Student();            // «шуканий» студент: потрібні лише ключові поля
    key.spec       = spec;
    key.matematyka = matematyka;
    key.prizv      = prizv;

    int L = 0, R = N - 1;
    while (L <= R)
    {
        int m = (L + R) / 2;
        if (StudentLess(p[m], key))         // p[m] стоїть перед шуканим – шукаємо праворуч
            L = m + 1;
        else if (StudentLess(key, p[m]))    // шуканий стоїть перед p[m] – шукаємо ліворуч
            R = m - 1;
        else
            return m;                       // усі три ключі збігаються
    }
    return -1;
}
