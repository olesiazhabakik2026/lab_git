/*
    Обчислення w за допомогою макросів та директив умовної компіляції:
        w = max((x-y)^2, |y-x|),  якщо z = 1
        w = min(x+y^2, z+x^2),    якщо z != 1
*/

#include <stdio.h>

#ifndef Z
#define Z 1                 // значення z (змінюй на 1 або інше для іншої гілки)
#endif

#define SQR(x)    ((x)*(x))                     // піднесення до квадрата
#define ABS(x)    (((x) < 0) ? -(x) : (x))      // модуль числа
#define MAX(a, b) (((a) > (b)) ? (a) : (b))     // максимум з двох
#define MIN(a, b) (((a) < (b)) ? (a) : (b))     // мінімум з двох

// виведення назви та значення дійсного числа
// символ '\' продовжує макрос, '#' перетворює аргумент у рядок
#define PRINTR(w) puts("rezult:"); \
                  printf(#w " = %f\n", (double)(w))

int main()
{
    double x, y, w;
    char ch;

    puts("Lab 9.2. Macros and preprocessing directives");
    printf("z = %d\n", Z);

    do
    {
        printf("Input x, y: ");
        scanf("%lf %lf", &x, &y);

#if Z == 1                  // якщо z = 1, компілюється ця гілка
        puts("z = 1: w = max((x-y)^2, |y-x|)");
        w = MAX(SQR(x - y), ABS(y - x));
#else                       // якщо z != 1, компілюється ця гілка
        puts("z != 1: w = min(x+y^2, z+x^2)");
        w = MIN(x + SQR(y), Z + SQR(x));
#endif                      // кінець блоку умовної компіляції

        PRINTR(w);

        printf("Repeat? y/n: ");
        scanf(" %c", &ch);
    } while (ch == 'y');

    return 0;
}