#include <iostream>
#include <iomanip>
#include <string>
#include <math.h>
using namespace std;


// Простір імен глобальних змінних (var.h + var.cpp)
namespace nsVar {
    int n;
    double x, x_p, x_k, dx, e, a, s;
}


// Обчислення доданку (dod.h + dod.cpp)
namespace nsDod {
    void dod() {
        using namespace nsVar;
        a *= x * x * (2 * n - 1) / (2 * n + 1);     // коефіцієнт рекурентності
    }
}


// Обчислення суми ряду (sum.h + sum.cpp)
namespace nsSum {
    void sum() {
        using namespace nsVar;
        using namespace nsDod;
        n = 0;
        a = x;                                      // перший доданок
        s = a;
        do {
            n++;
            dod();                                  // обчислення наступного доданку
            s += a;
        } while (fabs(a) > e);
        s *= 2;                                     // множник 2 з формули
    }
}


// Головна функція (Lab_9_1.cpp)
using namespace nsDod;
using namespace nsSum;
using namespace nsVar;

int main()
{
    cout << "x_p = "; cin >> x_p;
    cout << "x_k = "; cin >> x_k;
    cout << "dx  = "; cin >> dx;
    cout << "e   = "; cin >> e;
    cout << endl;

    // шапка таблиці
    cout << string(47, '-') << endl;
    cout << "|" << setw(9)  << "x"
         << "|" << setw(13) << "S (ряд)"
         << "|" << setw(15) << "ln((1+x)/(1-x))"
         << "|" << setw(5)  << "n" << "|" << endl;
    cout << string(47, '-') << endl;

    x = x_p;
    while (x <= x_k) {
        sum();                                      // обчислення суми

        cout << fixed << setprecision(5)
             << "|" << setw(9)  << x
             << "|" << setw(13) << s
             << "|" << setw(15) << log((1 + x) / (1 - x))
             << "|" << setw(5)  << n << "|" << endl;

        x += dx;
    }
    cout << string(47, '-') << endl;

    cin.get(); cin.get();
    return 0;
}