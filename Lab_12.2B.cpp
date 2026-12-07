#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
using namespace std;

enum Specialty {
    COMPUTER_SCIENCE,       
    INFORMATICS,            
    MATH_ECONOMICS,         
    PHYSICS_INFORMATICS,    
    LABOR_TRAINING          
};

// Третя оцінка: заповнене лише одне поле, залежно від спеціальності
union ThirdGrade {
    int programming;        // програмування
    int numericalMethods;   // чисельні методи
    int pedagogy;           // педагогіка
};

// Запис файлу: один студент
struct Student {
    char surname[32];       
    int course;             
    Specialty specialty;    
    int physics;            
    int math;               
    ThirdGrade third;       
};


// Назва спеціальності
const char* SpecialtyName(Specialty s)
{
    switch (s) {
        case COMPUTER_SCIENCE:    return "Комп'ютерні науки";
        case INFORMATICS:         return "Інформатика";
        case MATH_ECONOMICS:      return "Математика та економіка";
        case PHYSICS_INFORMATICS: return "Фізика та інформатика";
        case LABOR_TRAINING:      return "Трудове навчання";
    }
    return "";
}

// Назва предмета, з якого виставлена третя оцінка (для підказки при введенні)
const char* ThirdSubjectName(Specialty s)
{
    switch (s) {
        case COMPUTER_SCIENCE: return "programming";
        case INFORMATICS:      return "numerical methods";
        default:               return "pedagogy";
    }
}

// Записує третю оцінку у потрібне поле об'єднання
void SetThirdGrade(Student& s, int grade)
{
    switch (s.specialty) {
        case COMPUTER_SCIENCE: s.third.programming = grade;      break;
        case INFORMATICS:      s.third.numericalMethods = grade; break;
        default:               s.third.pedagogy = grade;         break;
    }
}

// Читає третю оцінку з потрібного поля об'єднання
int GetThirdGrade(const Student& s)
{
    switch (s.specialty) {
        case COMPUTER_SCIENCE: return s.third.programming;
        case INFORMATICS:      return s.third.numericalMethods;
        default:               return s.third.pedagogy;
    }
}

// Кількість символів UTF-8 рядка (setw рахує байти, а не літери)
int Utf8Length(const string& s)
{
    int n = 0;
    for (size_t i = 0; i < s.length(); i++)
        if ((s[i] & 0xC0) != 0x80)
            n++;
    return n;
}

// Вирівнює рядок по правому краю до ширини width символів
string PadLeft(const string& s, int width)
{
    int len = Utf8Length(s);
    if (len >= width) return s;
    return string(width - len, ' ') + s;
}

// Чи вчиться студент на «відмінно» (усі три оцінки - 5)
bool IsExcellent(const Student& s)
{
    return s.physics == 5 && s.math == 5 && GetThirdGrade(s) == 5;
}

// Чи має студент оцінку 5 з фізики
bool HasPhysics5(const Student& s)
{
    return s.physics == 5;
}


// Створення файлу студентів, які вводяться з клавіатури
void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary);          // відкрили файл для запису
    if (!fout) {
        cout << "Cannot open file " << fname << endl;
        return;
    }
    char ch = 'n';
    do {
        Student s = {};
        string surname;
        int spec = 0;
        int third = 0;

        cout << "surname: ";   cin >> surname;
        cout << "course: ";    cin >> s.course;
        do {
            cout << "specialty (1 - Computer science, 2 - Informatics, "
                    "3 - Math and economics, 4 - Physics and informatics, "
                    "5 - Labor training): ";
            cin >> spec;
        } while (cin && (spec < 1 || spec > 5));
        s.specialty = (Specialty)(spec - 1);
        cout << "physics: ";   cin >> s.physics;
        cout << "math: ";      cin >> s.math;
        cout << ThirdSubjectName(s.specialty) << ": "; cin >> third;
        if (!cin) break;                        // введення обірвалось

        strncpy(s.surname, surname.c_str(), sizeof(s.surname) - 1);
        SetThirdGrade(s, third);
        fout.write((char*)&s, sizeof(s));       // записали студента у файл

        cout << "continue? (y/n): "; cin >> ch;
    } while (cin && (ch == 'y' || ch == 'Y'));
    cout << endl;
}

// Кількість студентів у файлі
int CountStudents(const char* fname)
{
    ifstream f(fname, ios::binary);
    if (!f) return 0;
    int count = 0;
    Student s;
    while (f.read((char*)&s, sizeof(s)))
        count++;
    return count;
}

// Кількість студентів, які вчаться на «відмінно»
int CountExcellent(const char* fname)
{
    ifstream f(fname, ios::binary);
    if (!f) return 0;
    int count = 0;
    Student s;
    while (f.read((char*)&s, sizeof(s)))
        if (IsExcellent(s))
            count++;
    return count;
}

// Відсоток студентів, які вчаться на «відмінно»
double PercentExcellent(const char* fname)
{
    int total = CountStudents(fname);
    if (total == 0) return 0;
    return 100.0 * CountExcellent(fname) / total;
}

// Виведення файлу у вигляді таблиці (із заголовком і шапкою)
void PrintTable(const char* fname, ostream& out)
{
    ifstream f(fname, ios::binary);
    if (!f) {
        out << "Cannot open file " << fname << endl;
        return;
    }
    const int N = 9;
    const int w[N] = {3, 14, 5, 25, 7, 11, 14, 13, 10};
    const char* head[N] = {"№", "Прізвище", "Курс", "Спеціальність", "Фізика",
                           "Математика", "Програмування", "Чисельні мет.", "Педагогіка"};

    int total = N + 1;                          // роздільники "|"
    for (int i = 0; i < N; i++) total += w[i];
    string line(total, '-');

    out << "Список студентів" << endl;          // заголовок
    out << line << endl;
    out << "|";                                 // шапка
    for (int i = 0; i < N; i++)
        out << PadLeft(head[i], w[i]) << "|";
    out << endl << line << endl;

    Student s;
    int num = 0;
    while (f.read((char*)&s, sizeof(s))) {
        num++;
        string third = to_string(GetThirdGrade(s));
        out << "|" << PadLeft(to_string(num), w[0])
            << "|" << PadLeft(s.surname, w[1])
            << "|" << PadLeft(to_string(s.course), w[2])
            << "|" << PadLeft(SpecialtyName(s.specialty), w[3])
            << "|" << PadLeft(to_string(s.physics), w[4])
            << "|" << PadLeft(to_string(s.math), w[5])
            << "|" << PadLeft(s.specialty == COMPUTER_SCIENCE ? third : "", w[6])
            << "|" << PadLeft(s.specialty == INFORMATICS ? third : "", w[7])
            << "|" << PadLeft(s.specialty != COMPUTER_SCIENCE &&
                              s.specialty != INFORMATICS ? third : "", w[8])
            << "|" << endl;
    }
    out << line << endl;
}

// Виведення прізвищ студентів, які отримали з фізики «5»
void PrintPhysics5(const char* fname, ostream& out)
{
    ifstream f(fname, ios::binary);
    if (!f) {
        out << "Cannot open file " << fname << endl;
        return;
    }
    Student s;
    int found = 0;
    while (f.read((char*)&s, sizeof(s)))
        if (HasPhysics5(s)) {
            out << s.surname << endl;
            found++;
        }
    if (found == 0)
        out << "Студентів з оцінкою 5 з фізики немає" << endl;
}

int main()
{
    char fname[100];
    cout << "enter file name: "; cin >> fname;

    CreateBIN(fname);                           // сформували файл
    PrintTable(fname, cout);                    // вивели таблицю

    cout << endl << "Відсоток студентів, які вчаться на «відмінно»: "
         << fixed << setprecision(2) << PercentExcellent(fname) << "%" << endl;

    cout << endl << "Студенти з оцінкою 5 з фізики:" << endl;
    PrintPhysics5(fname, cout);

    return 0;
}