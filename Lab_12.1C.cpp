#include <stdio.h>
#include <stdbool.h>

// Створення файлу цілих чисел, які вводяться з клавіатури
void CreateBIN(const char* fname)
{
    FILE* f = fopen(fname, "wb");               // відкрили файл для запису
    if (f == NULL) {
        printf("Cannot open file %s\n", fname);
        return;
    }
    char ch;
    do {
        int x;
        printf("enter integer: ");
        if (scanf("%d", &x) != 1)               // некоректне введення - виходимо
            break;
        fwrite(&x, sizeof(x), 1, f);            // записали число у файл
        printf("continue? (y/n): ");
        if (scanf(" %c", &ch) != 1)
            break;
    } while (ch == 'y' || ch == 'Y');
    printf("\n");
    fclose(f);
}

// Перевірка: чи може число бути значенням cos x, тобто чи -1 <= x <= 1
bool IsCosValue(int x)
{
    return x >= -1 && x <= 1;
}

// Переписування з файлу f у файл g компонентів, які можуть бути значеннями cos x
void ProcessBIN(const char* fname, const char* gname)
{
    FILE* f = fopen(fname, "rb");               // відкрили файл для зчитування
    FILE* g = fopen(gname, "wb");               // відкрили файл для запису
    if (f == NULL || g == NULL) {
        printf("Cannot open file\n");
        if (f) fclose(f);
        if (g) fclose(g);
        return;
    }
    int x;                                      // прочитаний компонент
    while (fread(&x, sizeof(x), 1, f) == 1)     // поки можна прочитати число
        if (IsCosValue(x))
            fwrite(&x, sizeof(x), 1, g);        // записуємо його у файл g
    fclose(f);
    fclose(g);
}

// Виведення вмісту файлу на екран
void PrintBIN(const char* fname)
{
    FILE* f = fopen(fname, "rb");               // відкрили файл для зчитування
    if (f == NULL) {
        printf("Cannot open file %s\n", fname);
        return;
    }
    int x;
    while (fread(&x, sizeof(x), 1, f) == 1)
        printf("%d ", x);
    printf("\n");
    fclose(f);
}

int main(void)
{
    char fname[100], gname[100];

    printf("enter file name 1: "); scanf("%99s", fname);
    CreateBIN(fname);                           // сформували файл f
    printf("File 1:\n");
    PrintBIN(fname);

    printf("enter file name 2: "); scanf("%99s", gname);
    ProcessBIN(fname, gname);                   // переписали потрібні компоненти
    printf("File 2 (possible values of cos x):\n");
    PrintBIN(gname);                            // вивели результуючий файл

    return 0;
}
