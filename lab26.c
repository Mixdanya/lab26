#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

typedef struct motorcycle
{
    char brand[64];
    float power;
} Motorcycle;

typedef double (*CalcFunc)(double, double);

double op_add(double a, double b) { return a + b; }
double op_sub(double a, double b) { return a - b; }
double op_mul(double a, double b) { return a * b; }
double op_div(double a, double b) { return (b != 0.0) ? a / b : 0.0; }

int task1();
int task2();
int dz();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task1();
    task2();
    dz();
    return 0;
}

int task1()
{
    const char* words[5] = { "Си", "Алгоритмы", "Указатели", "Массив", "Рекурсия" };
    const char* ptrs[5];
    const char* tmp;
    int i, j;
    printf("\nЗадание 1 (сортировка массива указателей на строки)\n");
    for (i = 0; i < 5; i++)
        ptrs[i] = words[i];
    for (i = 0; i < 4; i++)
    {
        for (j = i + 1; j < 5; j++)
        {
            if (strcmp(ptrs[j], ptrs[i]) < 0)
            {
                tmp = ptrs[i];
                ptrs[i] = ptrs[j];
                ptrs[j] = tmp;
            }
        }
    }
    printf("Отсортировано через массив указателей:\n");
    for (i = 0; i < 5; i++)
        printf("%d. %s\n", i + 1, ptrs[i]);
    return 0;
}

int task2()
{
    Motorcycle items[4] = {
        { "Yamaha_R1", 200.0f },
        { "Honda_CBR600", 118.0f },
        { "Ducati_Panigale", 214.0f },
        { "Kawasaki_Ninja", 150.0f }
    };
    Motorcycle* ptrs[4];
    Motorcycle* tmp;
    int i, j;
    printf("\nЗадание 2 (массив указателей на структуры Мотоцикл)\n");
    for (i = 0; i < 4; i++)
        ptrs[i] = &items[i];
    for (i = 0; i < 3; i++)
    {
        for (j = i + 1; j < 4; j++)
        {
            if (ptrs[j]->power > ptrs[i]->power)
            {
                tmp = ptrs[i];
                ptrs[i] = ptrs[j];
                ptrs[j] = tmp;
            }
        }
    }
    printf("Сортировка по убыванию мощности (без перемещения структур):\n");
    for (i = 0; i < 4; i++)
        printf("%s - %.1f л.с.\n", ptrs[i]->brand, ptrs[i]->power);
    return 0;
}

int dz()
{
    CalcFunc ops[4] = { op_add, op_sub, op_mul, op_div };
    const char* names[4] = { "Сложение", "Вычитание", "Умножение", "Деление" };
    double a, b;
    int choice;
    printf("\nДомашнее задание (массив указателей на функции)\n");
    printf("Введите два числа: ");
    if (scanf("%lf %lf", &a, &b) != 2) return 0;
    printf("Выберите операцию (0 - +, 1 - -, 2 - *, 3 - /): ");
    if (scanf("%d", &choice) != 1 || choice < 0 || choice > 3)
    {
        printf("Неверный выбор.\n");
        return 0;
    }
    if (choice == 3 && b == 0.0)
        printf("Деление на ноль!\n");
    else
        printf("%s: %.4lf\n", names[choice], ops[choice](a, b));
    return 0;
}
