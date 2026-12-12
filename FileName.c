#define _CRT_SECURE_NO_DEPRECATE
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#define EPS 1e-9
#define FIXED_COUNT 10
#define GRAPH_WIDTH 40

double CalcY(double x, int* bad);
double CalcV(double x, int* bad);
int InSet(double x, double a, double b, double h, int kind);
void ClearInput();
int ReadInt(int* num);
int ReadDouble(double* num);
int ChooseFunc();
double* ReadValues(int count);
double* FillSteps(double xmin, double dx, int count);
double* FillRandom(double xmin, double xmax, int count);
double* FillInterval(double a, double b, double h, int kind, int* count);
double* CalcValues(double* xs, int count, double (*func)(double, int*), int* badFlags);
int FindRange(double* values, int* badFlags, int count, double* lo, double* hi);
int CalcPosition(double val, double lo, double hi, int width);
void PrintTable(const double* xs, const double* values, const int* badFlags, int count, char name);
void PrintGraph(const double* xs, const double* values, const int* badFlags, int count, char name);
double* GetArray(int* count);
double* SelectNegative(double* values, int count, int* negCount);
void ShellSort(double* array, int count);

int main()
{
    int cmd, mode, kind, bad, count, negCount, i;
    double x, a, b, h, val, xmin, xmax, dx;
    double* xs;
    double* values;
    double* negatives;
    int* badFlags;
    double (*func)(double, int*);
    char name;

    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    while (1)
    {
        puts("========== МЕНЮ ==========");
        puts("1. Найти значение Y(x) в точке");
        puts("2. Найти значение V(x) в точке");
        puts("3. Таблица значений Y(x)");
        puts("4. Таблица значений V(x)");
        puts("5. График функции");
        puts("6. Значения функции для набора значений x");
        puts("7. Значения функции от xmin с шагом dx (10 значений)");
        puts("8. Значения функции для N случайных x из (xmin, xmax)");
        puts("9. Индивидуальное задание: отрицательные элементы массива");
        puts("10. Выход из программы");
        puts("Ваш выбор");
        if (scanf("%d", &cmd) != 1)
        {
            ClearInput();
            printf("Ошибка: некорректный ввод!\n\n");
            continue;
        }
        if (cmd == 10)
        {
            break;
        }

        if (cmd < 1 || cmd > 9)
        {
            printf("Неверный выбор! Попробуйте снова.\n\n");
            continue;
        }

        if (cmd == 9)
        {
            values = GetArray(&count);
            if (values == NULL)
            {
                continue;
            }

            printf("Исходный массив (элементов: %d):\n", count);
            for (i = 0; i < count; i++)
            {
                printf("%12.4f", values[i]);
                if ((i + 1) % 5 == 0 || i == count - 1)
                {
                    printf("\n");
                }
            }

            negatives = SelectNegative(values, count, &negCount);
            if (negCount == 0)
            {
                puts("\nОтрицательных чисел в массиве нет.");
            }
            else if (negatives == NULL)
            {
                printf("\nОшибка: не удалось выделить память!\n");
            }
            else
            {
                ShellSort(negatives, negCount);
                puts("");
                printf("Отрицательные числа по возрастанию (элементов: %d):\n", negCount);
                for (i = 0; i < negCount; i++)
                {
                    printf("%12.4f", negatives[i]);
                    if ((i + 1) % 5 == 0 || i == negCount - 1)
                    {
                        printf("\n");
                    }
                }
                free(negatives);
            }
            free(values);
            puts("\n");
            continue;
        }

        if (cmd <= 2)
        {
            mode = cmd;
        }
        else if (cmd <= 4)
        {
            mode = cmd - 2;
        }
        else
        {
            mode = ChooseFunc();
            if (mode == 0)
            {
                continue;
            }
        }

        if (mode == 1)
        {
            func = CalcY;
            name = 'Y';
        }
        else
        {
            func = CalcV;
            name = 'V';
        }

        if (cmd <= 2)
        {
            puts("Введите x");
            if (!ReadDouble(&x))
            {
                continue;
            }
            val = func(x, &bad);
            if (bad)
            {
                printf("Ошибка: x вне ОДЗ (sin(x) = 0)\n\n");
            }
            else
            {
                printf("%c(%.4f) = %.10f\n\n", name, x, val);
            }
            continue;
        }

        if (cmd == 6)
        {
            puts("Введите количество значений x");
            if (!ReadInt(&count))
            {
                continue;
            }
            if (count < 1)
            {
                printf("Ошибка: количество значений должно быть больше нуля!\n\n");
                continue;
            }
            xs = ReadValues(count);
        }
        else if (cmd == 7)
        {
            puts("Введите начальное значение (xmin)");
            if (!ReadDouble(&xmin))
            {
                continue;
            }
            puts("Введите шаг (dx > 0)");
            if (!ReadDouble(&dx))
            {
                continue;
            }
            if (dx <= 0)
            {
                printf("Ошибка: шаг должен быть строго больше нуля!\n\n");
                continue;
            }
            count = FIXED_COUNT;
            xs = FillSteps(xmin, dx, count);
        }
        else if (cmd == 8)
        {
            puts("Введите количество значений (N)");
            if (!ReadInt(&count))
            {
                continue;
            }
            puts("Введите левую границу (xmin)");
            if (!ReadDouble(&xmin))
            {
                continue;
            }
            puts("Введите правую границу (xmax)");
            if (!ReadDouble(&xmax))
            {
                continue;
            }
            if (count < 1)
            {
                printf("Ошибка: количество значений должно быть больше нуля!\n\n");
                continue;
            }
            if (xmin >= xmax)
            {
                printf("Ошибка: левая граница должна быть меньше правой!\n\n");
                continue;
            }
            xs = FillRandom(xmin, xmax, count);
        }
        else
        {
            puts("Введите левую границу (a)");
            if (!ReadDouble(&a))
            {
                continue;
            }
            puts("Введите правую границу (b)");
            if (!ReadDouble(&b))
            {
                continue;
            }
            puts("Введите шаг (h > 0)");
            if (!ReadDouble(&h))
            {
                continue;
            }
            puts("Тип промежутка: 1 - (a,b)  2 - [a,b)  3 - (a,b]  4 - [a,b]");
            if (!ReadInt(&kind))
            {
                continue;
            }

            if (h <= 0)
            {
                printf("Ошибка: шаг должен быть строго больше нуля!\n\n");
                continue;
            }
            if (a >= b)
            {
                printf("Ошибка: левая граница должна быть меньше правой!\n\n");
                continue;
            }
            if (kind < 1 || kind > 4)
            {
                printf("Ошибка: неверный тип промежутка!\n\n");
                continue;
            }
            xs = FillInterval(a, b, h, kind, &count);
        }

        if (xs == NULL)
        {
            printf("Ошибка: не удалось получить значения x!\n\n");
            continue;
        }
        if (count == 0)
        {
            printf("Ошибка: в заданном промежутке нет ни одной точки!\n\n");
            free(xs);
            continue;
        }

        badFlags = (int*)malloc(count * sizeof(int));
        values = NULL;
        if (badFlags != NULL)
        {
            values = CalcValues(xs, count, func, badFlags);
        }
        if (values == NULL)
        {
            printf("Ошибка: не удалось выделить память!\n\n");
            free(xs);
            free(badFlags);
            continue;
        }

        if (cmd == 5)
        {
            PrintGraph(xs, values, badFlags, count, name);
        }
        else
        {
            PrintTable(xs, values, badFlags, count, name);
        }

        free(xs);
        free(values);
        free(badFlags);
        puts("\n");
    }

    puts("\nПрограмма завершена.");
    return 0;
}

double CalcY(double x, int* bad)
{
    double s, res;

    *bad = 0;
    s = sin(x);
    if (fabs(s) < EPS)
    {
        *bad = 1;
        return 0.0;
    }
    res = pow(x, 3.0) + x / s;
    return res;
}

double CalcV(double x, int* bad)
{
    *bad = 0;
    if (x < 10.0)
    {
        return 0.5 * pow(x, 2.0) - sin(x);
    }
    else if (x <= 15.0)
    {
        return exp(x + 1.0);
    }
    else
    {
        return sin(pow(x, 2.0) + 1.0);
    }
}

int InSet(double x, double a, double b, double h, int kind)
{
    double tol;
    int atLeft, atRight;

    tol = h / 10000.0;
    if (x < a - tol || x > b + tol)
    {
        return 0;
    }
    atLeft = fabs(x - a) < tol;
    atRight = fabs(x - b) < tol;
    if (atLeft && (kind == 1 || kind == 3))
    {
        return 0;
    }
    if (atRight && (kind == 1 || kind == 2))
    {
        return 0;
    }
    return 1;
}

void ClearInput()
{
    int ch;

    ch = getchar();
    while (ch != '\n' && ch != EOF)
    {
        ch = getchar();
    }
}

int ReadInt(int* num)
{
    if (scanf("%d", num) != 1)
    {
        ClearInput();
        printf("Ошибка: введено не число!\n\n");
        return 0;
    }
    return 1;
}

int ReadDouble(double* num)
{
    if (scanf("%lf", num) != 1)
    {
        ClearInput();
        printf("Ошибка: введено не число!\n\n");
        return 0;
    }
    return 1;
}

int ChooseFunc()
{
    int mode;

    puts("Выберите функцию: 1 - Y(x), 2 - V(x)");
    if (!ReadInt(&mode))
    {
        return 0;
    }
    if (mode != 1 && mode != 2)
    {
        printf("Неверный выбор функции!\n\n");
        return 0;
    }
    return mode;
}

double* ReadValues(int count)
{
    int i;
    double* values;

    values = (double*)malloc(count * sizeof(double));
    if (values == NULL)
    {
        return NULL;
    }

    for (i = 0; i < count; i++)
    {
        printf("x[%d] = ", i + 1);
        if (!ReadDouble(&values[i]))
        {
            free(values);
            return NULL;
        }
    }
    return values;
}

double* FillSteps(double xmin, double dx, int count)
{
    int i;
    double* values;

    values = (double*)malloc(count * sizeof(double));
    if (values == NULL)
    {
        return NULL;
    }

    for (i = 0; i < count; i++)
    {
        values[i] = xmin + i * dx;
    }
    return values;
}

double* FillRandom(double xmin, double xmax, int count)
{
    int i;
    double* values;

    values = (double*)malloc(count * sizeof(double));
    if (values == NULL)
    {
        return NULL;
    }

    for (i = 0; i < count; i++)
    {
        values[i] = xmin + (rand() + 1.0) / (RAND_MAX + 2.0) * (xmax - xmin);
    }
    return values;
}

double* FillInterval(double a, double b, double h, int kind, int* count)
{
    int i, n;
    double x;
    double* values;

    n = (int)round((b - a) / h) + 1;
    values = (double*)malloc(n * sizeof(double));
    if (values == NULL)
    {
        return NULL;
    }

    *count = 0;
    for (i = 0; i < n; i++)
    {
        x = a + i * h;
        if (InSet(x, a, b, h, kind))
        {
            values[*count] = x;
            (*count)++;
        }
    }
    return values;
}

double* CalcValues(double* xs, int count, double (*func)(double, int*), int* badFlags)
{
    int i;
    double* values;

    values = (double*)malloc(count * sizeof(double));
    if (values == NULL)
    {
        return NULL;
    }

    for (i = 0; i < count; i++)
    {
        values[i] = func(xs[i], &badFlags[i]);
    }
    return values;
}

int FindRange(double* values, int* badFlags, int count, double* lo, double* hi)
{
    int i, validCount;

    *lo = 0.0;
    *hi = 0.0;
    validCount = 0;
    for (i = 0; i < count; i++)
    {
        if (badFlags[i])
        {
            continue;
        }
        if (validCount == 0)
        {
            *lo = values[i];
            *hi = values[i];
        }
        else
        {
            if (values[i] < *lo)
            {
                *lo = values[i];
            }
            if (values[i] > *hi)
            {
                *hi = values[i];
            }
        }
        validCount++;
    }
    return validCount;
}

int CalcPosition(double val, double lo, double hi, int width)
{
    int pos;
    double span;

    span = hi - lo;
    if (span < EPS)
    {
        return 0;
    }
    pos = (int)((val - lo) / span * (width - 1) + 0.5);
    if (pos < 0)
    {
        pos = 0;
    }
    if (pos > width - 1)
    {
        pos = width - 1;
    }
    return pos;
}

void PrintTable(const double* xs, const double* values, const int* badFlags, int count, char name)
{
    int i;

    puts("\n---------------------------------------");
    printf("    ТАБЛИЦА ЗНАЧЕНИЙ ФУНКЦИИ %c(x)\n", name);
    puts("---------------------------------------");
    printf("      X       |         %c(X)\n", name);
    puts("---------------------------------------");
    for (i = 0; i < count; i++)
    {
        if (badFlags[i])
        {
            printf(" %12.4f | точка вне ОДЗ (sin x = 0)\n", xs[i]);
        }
        else
        {
            printf(" %12.4f | %20.10f\n", xs[i], values[i]);
        }
    }
    puts("---------------------------------------");
}

void PrintGraph(const double* xs, const double* values, const int* badFlags, int count, char name)
{
    int i, j, pos, validCount;
    double lo, hi;

    puts("\n--- ГРАФИК ФУНКЦИИ ---\n");
    validCount = FindRange(values, badFlags, count, &lo, &hi);
    if (validCount == 0)
    {
        printf("Невозможно построить график (нет корректных значений ОДЗ).\n");
        return;
    }

    printf("Ось значений %c(x) направлена вправо: от %.4f до %.4f\n", name, lo, hi);
    printf("%8s | %-*.4f%*.4f\n", "x", GRAPH_WIDTH / 2, lo, GRAPH_WIDTH - GRAPH_WIDTH / 2, hi);
    printf("%8s | ", "");
    for (j = 0; j < GRAPH_WIDTH; j++)
    {
        printf("-");
    }
    printf("> %c(x)\n", name);

    for (i = 0; i < count; i++)
    {
        printf("%8.3f | ", xs[i]);
        if (badFlags[i])
        {
            printf("Вне ОДЗ\n");
        }
        else
        {
            pos = CalcPosition(values[i], lo, hi, GRAPH_WIDTH);
            for (j = 0; j < pos; j++)
            {
                printf(" ");
            }
            printf("*\n");
        }
    }
}

double* GetArray(int* count)
{
    int source;
    double xmin, xmax;
    double* values;

    puts("Введите количество элементов массива");
    if (!ReadInt(count))
    {
        return NULL;
    }
    if (*count < 1)
    {
        printf("Ошибка: количество элементов должно быть больше нуля!\n\n");
        return NULL;
    }

    puts("Способ получения массива: 1 - ввести вручную, 2 - сгенерировать");
    if (!ReadInt(&source))
    {
        return NULL;
    }

    if (source == 1)
    {
        values = ReadValues(*count);
    }
    else if (source == 2)
    {
        puts("Введите левую границу (xmin)");
        if (!ReadDouble(&xmin))
        {
            return NULL;
        }
        puts("Введите правую границу (xmax)");
        if (!ReadDouble(&xmax))
        {
            return NULL;
        }
        if (xmin >= xmax)
        {
            printf("Ошибка: левая граница должна быть меньше правой!\n\n");
            return NULL;
        }
        values = FillRandom(xmin, xmax, *count);
    }
    else
    {
        printf("Ошибка: неверный способ получения массива!\n\n");
        return NULL;
    }

    if (values == NULL)
    {
        printf("Ошибка: не удалось получить массив!\n\n");
    }
    return values;
}

double* SelectNegative(double* values, int count, int* negCount)
{
    int i, pos;
    double* negatives;

    *negCount = 0;
    for (i = 0; i < count; i++)
    {
        if (values[i] < 0)
        {
            (*negCount)++;
        }
    }
    if (*negCount == 0)
    {
        return NULL;
    }

    negatives = (double*)malloc(*negCount * sizeof(double));
    if (negatives == NULL)
    {
        return NULL;
    }

    pos = 0;
    for (i = 0; i < count; i++)
    {
        if (values[i] < 0)
        {
            negatives[pos] = values[i];
            pos++;
        }
    }
    return negatives;
}

void ShellSort(double* array, int count)
{
    int i, j, gap;
    double temp;

    gap = count / 2;
    while (gap > 0)
    {
        for (i = gap; i < count; i++)
        {
            temp = array[i];
            j = i;
            while (j >= gap && array[j - gap] > temp)
            {
                array[j] = array[j - gap];
                j -= gap;
            }
            array[j] = temp;
        }
        gap /= 2;
    }
}
