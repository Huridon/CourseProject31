#define _CRT_SECURE_NO_DEPRECATE
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#define EPS 1e-9
#define FIXED_COUNT 10

double CalcY(double x, int* bad);
double CalcV(double x);
double CalcAny(double x, int mode, int* bad);
int InSet(double x, double a, double b, double h, int kind);
void ClearInput();
int ReadInt(int* num);
int ReadDouble(double* num);
int ChooseFunc();
double* ReadValues(int count);
double* FillSteps(double xmin, double dx, int count);
double* FillRandom(double xmin, double xmax, int count);
void ShowHeader(int mode);
void ShowRow(double x, int mode);
void ShowValues(double* values, int count, int mode);
void ShowTable(double a, double b, double h, int mode, int kind);
void ShowGraph(double a, double b, double h, int mode, int kind);
double* GetArray(int* count);
double* SelectNegative(double* values, int count, int* negCount);
void ShellSort(double* array, int count);
void ShowArray(double* values, int count, const char* title);

int main()
{
    int cmd, mode, kind, bad, count, negCount;
    double x, a, b, h, val, xmin, xmax, dx;
    double* values;
    double* negatives;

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
            break;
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

        if (cmd == 1 || cmd == 2)
        {
            puts("Введите x");
            scanf("%lf", &x);
            val = CalcAny(x, cmd, &bad);
            if (bad)
            {
                printf("Ошибка: x вне ОДЗ (sin(x) = 0)\n\n");
            }
            else if (cmd == 1)
            {
                printf("Y(%.4f) = %.10f\n\n", x, val);
            }
            else
            {
                printf("V(%.4f) = %.10f\n\n", x, val);
            }
            continue;
        }

        if (cmd == 9)
        {
            values = GetArray(&count);
            if (values == NULL)
            {
                continue;
            }

            ShowArray(values, count, "Исходный массив");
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
                ShowArray(negatives, negCount, "Отрицательные числа по возрастанию");
                free(negatives);
            }
            free(values);
            puts("\n");
            continue;
        }

        if (cmd >= 6)
        {
            mode = ChooseFunc();
            if (mode == 0)
            {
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
                values = ReadValues(count);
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
                values = FillSteps(xmin, dx, count);
            }
            else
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
                values = FillRandom(xmin, xmax, count);
            }

            if (values == NULL)
            {
                printf("Ошибка: не удалось получить значения x!\n\n");
                continue;
            }
            ShowValues(values, count, mode);
            free(values);
            puts("\n");
            continue;
        }

        if (cmd == 5)
        {
            mode = ChooseFunc();
            if (mode == 0)
            {
                continue;
            }
        }
        else
        {
            mode = cmd - 2;
        }

        puts("Введите левую границу (a)");
        scanf("%lf", &a);
        puts("Введите правую границу (b)");
        scanf("%lf", &b);
        puts("Введите шаг (h > 0)");
        scanf("%lf", &h);
        puts("Тип промежутка: 1 - (a,b)  2 - [a,b)  3 - (a,b]  4 - [a,b]");
        scanf("%d", &kind);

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

        if (cmd == 5)
        {
            puts("\n--- ГРАФИК ФУНКЦИИ ---\n");
            ShowGraph(a, b, h, mode, kind);
        }
        else
        {
            ShowTable(a, b, h, mode, kind);
        }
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

double CalcV(double x)
{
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

double CalcAny(double x, int mode, int* bad)
{
    if (mode == 1)
    {
        return CalcY(x, bad);
    }
    *bad = 0;
    return CalcV(x);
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

void ShowHeader(int mode)
{
    puts("\n---------------------------------------");
    if (mode == 1)
    {
        puts("    ТАБЛИЦА ЗНАЧЕНИЙ ФУНКЦИИ Y(x)");
        puts("---------------------------------------");
        puts("      X       |         Y(X)         ");
    }
    else
    {
        puts("    ТАБЛИЦА ЗНАЧЕНИЙ ФУНКЦИИ V(x)");
        puts("---------------------------------------");
        puts("      X       |         V(X)         ");
    }
    puts("---------------------------------------");
}

void ShowRow(double x, int mode)
{
    int bad;
    double val;

    val = CalcAny(x, mode, &bad);
    if (bad)
    {
        printf(" %12.4f | точка вне ОДЗ (sin x = 0)\n", x);
    }
    else
    {
        printf(" %12.4f | %20.10f\n", x, val);
    }
}

void ShowValues(double* values, int count, int mode)
{
    int i;

    ShowHeader(mode);
    for (i = 0; i < count; i++)
    {
        ShowRow(values[i], mode);
    }
    puts("---------------------------------------");
}

void ShowTable(double a, double b, double h, int mode, int kind)
{
    int i, n;
    double x;

    n = (int)round((b - a) / h) + 1;

    ShowHeader(mode);
    for (i = 0; i < n; i++)
    {
        x = a + i * h;
        if (!InSet(x, a, b, h, kind))
        {
            continue;
        }
        ShowRow(x, mode);
    }
    puts("---------------------------------------");
}

void ShowGraph(double a, double b, double h, int mode, int kind)
{
    int i, j, n, bad, pos, found, width;
    double x, val, lo, hi, span;

    n = (int)round((b - a) / h) + 1;
    width = 40;
    found = 0;
    lo = 0.0;
    hi = 0.0;

    for (i = 0; i < n; i++)
    {
        x = a + i * h;
        if (!InSet(x, a, b, h, kind))
        {
            continue;
        }
        val = CalcAny(x, mode, &bad);
        if (bad)
        {
            continue;
        }
        if (!found)
        {
            lo = val;
            hi = val;
            found = 1;
        }
        else
        {
            if (val < lo)
            {
                lo = val;
            }
            if (val > hi)
            {
                hi = val;
            }
        }
    }

    if (!found)
    {
        printf("Невозможно построить график (нет корректных значений ОДЗ).\n");
        return;
    }

    span = hi - lo;
    if (span < EPS)
    {
        span = 1.0;
    }

    for (i = 0; i < n; i++)
    {
        x = a + i * h;
        if (!InSet(x, a, b, h, kind))
        {
            continue;
        }
        printf("%8.3f | ", x);

        val = CalcAny(x, mode, &bad);
        if (bad)
        {
            printf("Вне ОДЗ\n");
            continue;
        }

        pos = (int)((val - lo) / span * width);
        if (pos < 0)
        {
            pos = 0;
        }
        if (pos >= width)
        {
            pos = width - 1;
        }

        for (j = 0; j < pos; j++)
        {
            printf(" ");
        }
        printf("*\n");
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

void ShowArray(double* values, int count, const char* title)
{
    int i;

    printf("%s (элементов: %d):\n", title, count);
    for (i = 0; i < count; i++)
    {
        printf("%12.4f", values[i]);
        if ((i + 1) % 5 == 0 || i == count - 1)
        {
            printf("\n");
        }
    }
}
