// Опрацювання багатовимірних масивів рекурсивними способами.
// Варіант 5: сума мінімальних елементів по непарних рядках матриці (k x n)

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

// заповнює один рядок i випадковими числами (рекурсія по стовпцях j)
void CreateRow(int** a, const int i, const int n, const int low, const int high, int j)
{
    a[i][j] = low + rand() % (high - low + 1);
    if (j < n - 1)
        CreateRow(a, i, n, low, high, j + 1);
}

// заповнює всю матрицю (рекурсія по рядках i)
void CreateRows(int** a, const int k, const int n, const int low, const int high, int i)
{
    CreateRow(a, i, n, low, high, 0);
    if (i < k - 1)
        CreateRows(a, k, n, low, high, i + 1);
}

// виводить один рядок i (рекурсія по стовпцях j)
void PrintRow(int** a, const int i, const int n, int j)
{
    cout << setw(4) << a[i][j];
    if (j < n - 1)
        PrintRow(a, i, n, j + 1);
    else
        cout << endl;
}

// виводить всю матрицю (рекурсія по рядках i)
void PrintRows(int** a, const int k, const int n, int i)
{
    PrintRow(a, i, n, 0);
    if (i < k - 1)
        PrintRows(a, k, n, i + 1);
    else
        cout << endl;
}

// шукає мінімум у рядку i (рекурсія по стовпцях j)
void MinInRow(int** a, const int i, const int n, int j, int& min)
{
    if (a[i][j] < min)
        min = a[i][j];
    if (j < n - 1)
        MinInRow(a, i, n, j + 1, min);
}

// додає мінімуми непарних рядків до sum (рекурсія по рядках i)
void SumMinOddRows(int** a, const int k, const int n, int i, int& sum)
{
    if (i % 2 == 0)   // i = 0, 2, 4... це 1-й, 3-й, 5-й... рядки
    {
        int min = a[i][0];
        MinInRow(a, i, n, 0, min);
        sum += min;
    }
    if (i < k - 1)
        SumMinOddRows(a, k, n, i + 1, sum);
}

int main()
{
    srand((unsigned) time(NULL));

    int k, n;
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> n;
    cout << endl;

    int** a = new int*[k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    int low = -9, high = 9;
    CreateRows(a, k, n, low, high, 0);

    PrintRows(a, k, n, 0);

    int sum = 0;
    SumMinOddRows(a, k, n, 0, sum);
    cout << "sum = " << sum << endl;

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}