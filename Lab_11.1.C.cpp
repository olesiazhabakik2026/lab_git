#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define LINE_SIZE 4096                  // максимальна довжина рядка файлу

// Виведення вмісту файлу на екран
void PrintTXT(const char* fname)
{
    FILE* fin = fopen(fname, "r");      // відкрили файл для зчитування
    if (fin == NULL)
        return;

    char s[LINE_SIZE];                  // прочитаний рядок
    while (fgets(s, sizeof(s), fin))    // поки можна прочитати рядок
        printf("%s", s);                // виводимо його на екран (символ '\n' уже в рядку)
    printf("\n");

    fclose(fin);
}

// Обчислює, скільки разів підрядок pattern трапляється в рядку line
int CountInLine(const char* line, const char* pattern)
{
    int k = 0;                          // кількість входжень
    const char* pos = strstr(line, pattern);    // шукаємо перше входження
    while (pos != NULL)                 // поки входження знаходяться
    {
        k++;
        pos = strstr(pos + 1, pattern); // шукаємо наступне
    }
    return k;
}

// Обчислює кількість пар символів «кома, тире» (s[i][j] = ',', s[i][j+1] = тире)
// у файлі fname. Кількість повертається через параметр count.
// Результат функції: true – файл відкрито, false – файл не вдалося відкрити.
bool CountCommaDash(const char* fname, int* count)
{
    FILE* fin = fopen(fname, "r");      // відкрили файл для зчитування
    if (fin == NULL)
        return false;

    // Можливі варіанти «кома + тире»: дефіс, коротке тире, довге тире (UTF-8),
    // а також тире в кодуванні Windows-1251
    const char* patterns[] = {
        ",-",
        ",\xE2\x80\x93",                // кома + «–»
        ",\xE2\x80\x94",                // кома + «—»
        ",\x96",                        // кома + «–» (Windows-1251)
        ",\x97"                         // кома + «—» (Windows-1251)
    };
    const int P = sizeof(patterns) / sizeof(patterns[0]);

    *count = 0;
    char s[LINE_SIZE];                  // прочитаний рядок
    while (fgets(s, sizeof(s), fin))    // поки можна прочитати рядок
        for (int i = 0; i < P; i++)
            *count += CountInLine(s, patterns[i]);  // кома і тире мають бути в одному рядку поруч

    fclose(fin);
    return true;
}

int main()
{
    char fname[100];                    // ім'я файлу
    printf("enter file name: ");
    if (fgets(fname, sizeof(fname), stdin) == NULL)
        return 1;
    fname[strcspn(fname, "\r\n")] = '\0';   // прибираємо символ кінця рядка

    int count;
    if (!CountCommaDash(fname, &count))
    {
        printf("Не вдалося відкрити файл %s\n", fname);
        return 1;
    }

    printf("\nВміст файлу:\n");
    PrintTXT(fname);

    if (count > 0)
        printf("Так, у файлі є кома, після якої йде тире. Кількість таких пар: %d\n", count);
    else
        printf("Ні, у файлі немає коми, після якої йде тире.\n");

    return 0;
}