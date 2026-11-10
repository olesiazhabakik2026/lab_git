#include <iostream>
#include <iomanip>
#include <time.h>
 
using namespace std;
 
void Create(int** a, const int k, const int n, const int Low, const int High);
void Print(int** a, const int k, const int n);
int SumMinOdd(int** a, const int k, const int n);
 
int main()
{
    srand((unsigned)time(NULL));
 
    int Low  = -10;             // нижня межа значень елементів
    int High = 50;              // верхня межа значень елементів
 
    int k;                      // кількість рядків матриці
    int n;                      // кількість стовпчиків матриці
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> n;
 
    int** a = new int*[k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];
 
    Create(a, k, n, Low, High);
    Print(a, k, n);
 
    cout << "sum of min elements in odd rows = " << SumMinOdd(a, k, n) << endl;
 
    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;
 
    return 0;
}
 
void Create(int** a, const int k, const int n, const int Low, const int High)
{
    for (int i = 0; i < k; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}
 
void Print(int** a, const int k, const int n)
{
    cout << endl;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}
 
int SumMinOdd(int** a, const int k, const int n)
{
    int sum = 0;                        // сума мінімальних елементів
    for (int i = 0; i < k; i += 2)      // непарні рядки: 1-й, 3-й, 5-й ... (індекси 0, 2, 4 ...)
    {
        int minEl = a[i][0];            // мінімум поточного рядка
        for (int j = 1; j < n; j++)
            if (a[i][j] < minEl)
                minEl = a[i][j];
        sum += minEl;
    }
    return sum;
}
 