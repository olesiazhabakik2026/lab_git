#include <iostream>
#include <iomanip>
#include <time.h>
 
using namespace std;
 
void CreateRec(int** a, const int rowCount, const int colCount, const int Low, const int High, int i, int j);
void PrintRec(int** a, const int rowCount, const int colCount, int i, int j);
void SortRec(int** a, const int rowCount, const int colCount, int i0, int i1);
void ChangeRec(int** a, const int row1, const int row2, const int colCount, int j);
void CalcRec(int** a, const int rowCount, const int colCount, int& S, int& k, int i, int j);
 
int main()
{
    srand((unsigned)time(NULL));
 
    int Low  = -8;
    int High = 42;
 
    int rowCount = 8;
    int colCount = 7;
 
    int** a = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];
 
    CreateRec(a, rowCount, colCount, Low, High, 0, 0);
    cout << endl;
    PrintRec(a, rowCount, colCount, 0, 0);
    SortRec(a, rowCount, colCount, 0, 0);
    cout << endl;
    PrintRec(a, rowCount, colCount, 0, 0);
 
    int S = 0;
    int k = 0;
    CalcRec(a, rowCount, colCount, S, k, 0, 0);
    cout << "S = " << S << endl;
    cout << "k = " << k << endl;
    cout << endl;
    PrintRec(a, rowCount, colCount, 0, 0);
 
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;
 
    return 0;
}
 
void CreateRec(int** a, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    if (i >= rowCount)
        return;
    if (j >= colCount)
    {
        CreateRec(a, rowCount, colCount, Low, High, i + 1, 0);
        return;
    }
    a[i][j] = Low + rand() % (High - Low + 1);
    CreateRec(a, rowCount, colCount, Low, High, i, j + 1);
}
 
void PrintRec(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i >= rowCount)
    {
        cout << endl;
        return;
    }
    if (j >= colCount)
    {
        cout << endl;
        PrintRec(a, rowCount, colCount, i + 1, 0);
        return;
    }
    cout << setw(4) << a[i][j];
    PrintRec(a, rowCount, colCount, i, j + 1);
}
 
void SortRec(int** a, const int rowCount, const int colCount, int i0, int i1)
{
    if (i0 >= rowCount - 1)
        return;
    if (i1 >= rowCount - i0 - 1)
    {
        SortRec(a, rowCount, colCount, i0 + 1, 0);
        return;
    }
    if ((a[i1][0] < a[i1 + 1][0])
        ||
        (a[i1][0] == a[i1 + 1][0] &&
         a[i1][1] < a[i1 + 1][1])
        ||
        (a[i1][0] == a[i1 + 1][0] &&
         a[i1][1] == a[i1 + 1][1] &&
         a[i1][2] > a[i1 + 1][2]))
        ChangeRec(a, i1, i1 + 1, colCount, 0);
    SortRec(a, rowCount, colCount, i0, i1 + 1);
}
 
void ChangeRec(int** a, const int row1, const int row2, const int colCount, int j)
{
    if (j >= colCount)
        return;
    int tmp = a[row1][j];
    a[row1][j] = a[row2][j];
    a[row2][j] = tmp;
    ChangeRec(a, row1, row2, colCount, j + 1);
}
 
void CalcRec(int** a, const int rowCount, const int colCount, int& S, int& k, int i, int j)
{
    if (i >= rowCount)
        return;
    if (j >= colCount)
    {
        CalcRec(a, rowCount, colCount, S, k, i + 1, 0);
        return;
    }
    if (a[i][j] > 0 && !(i % 2 == 0 && j % 2 == 0))
    {
        S += a[i][j];
        k++;
        a[i][j] = 0;
    }
    CalcRec(a, rowCount, colCount, S, k, i, j + 1);
}
 