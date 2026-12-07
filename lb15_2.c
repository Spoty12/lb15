
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#define N 7

// Заполнение массива случайными числами
void fillArray(int a[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            a[i][j] = rand() % 21 - 10;
        }
    }
}

// Вывод массива на экран
void printArray(int a[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%5d", a[i][j]);
        }
        printf("\n");
    }
}

// Транспонирование массива
void transposeArray(int a[N][N], int b[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            b[j][i] = a[i][j];
        }
    }
}

// Вычисление сумм и количества элементов
void calculate(int a[N][N])
{
    int sum1 = 0, sum2 = 0, sum7 = 0;
    int count1 = 0, count2 = 0;
    int sum5 = 0, count5 = 0;
    int sum6 = 0, count6 = 0;

    // 1. Сумма элементов второго столбца, больших 10
    for (int i = 0; i < N; i++)
    {
        if (a[i][1] > 10)
            sum1 += a[i][1];
    }

    // 2. Сумма элементов третьей строки, не превышающих 25
    for (int j = 0; j < N; j++)
    {
        if (a[2][j] <= 25)
            sum2 += a[2][j];
    }

    // 3. Количество ненулевых элементов первой строки
    for (int j = 0; j < N; j++)
    {
        if (a[0][j] != 0)
            count1++;
    }

    // 4. Количество элементов второго столбца, меньших -5
    for (int i = 0; i < N; i++)
    {
        if (a[i][1] < -5)
            count2++;
    }

    // 5. Среднее арифметическое четных элементов третьего столбца
    for (int i = 0; i < N; i++)
    {
        if (a[i][2] % 2 == 0)
        {
            sum5 += a[i][2];
            count5++;
        }
    }

    // 6. Среднее арифметическое элементов четвертой строки, кратных 3
    for (int j = 0; j < N; j++)
    {
        if (a[3][j] % 3 == 0)
        {
            sum6 += a[3][j];
            count6++;
        }
    }

    // 7. Сумма отрицательных элементов пятой строки
    for (int j = 0; j < N; j++)
    {
        if (a[4][j] < 0)
            sum7 += a[4][j];
    }

    printf("\nРЕЗУЛЬТАТЫ ВЫЧИСЛЕНИЙ:\n");

    printf("1. Сумма элементов второго столбца > 10: %d\n", sum1);
    printf("2. Сумма элементов третьей строки <= 25: %d\n", sum2);
    printf("3. Количество ненулевых элементов первой строки: %d\n", count1);
    printf("4. Количество элементов второго столбца < -5: %d\n", count2);

    if (count5 > 0)
        printf("5. Среднее четных элементов третьего столбца: %.2f\n",
            (double)sum5 / count5);
    else
        printf("5. Четных элементов в третьем столбце нет.\n");

    if (count6 > 0)
        printf("6. Среднее элементов четвертой строки, кратных 3: %.2f\n",
            (double)sum6 / count6);
    else
        printf("6. Элементов, кратных 3, в четвертой строке нет.\n");

    printf("7. Сумма отрицательных элементов пятой строки: %d\n", sum7);
}

// Подсчет одинаковых соседних элементов
void countPairs(int a[N][N])
{
    int horizontal = 0;
    int vertical = 0;

    // Поиск одинаковых соседей в строках
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N - 1; j++)
        {
            if (a[i][j] == a[i][j + 1])
                horizontal++;
        }
    }

    // Поиск одинаковых соседей в столбцах
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N - 1; i++)
        {
            if (a[i][j] == a[i + 1][j])
                vertical++;
        }
    }

    printf("\nОдинаковые соседние элементы:\n");
    printf("В одной строке: %d пар\n", horizontal);
    printf("В одном столбце: %d пар\n", vertical);
    printf("Всего пар: %d\n", horizontal + vertical);
}

// Поиск максимального элемента и его координат
void findMax(int a[N][N])
{
    int max = a[0][0];
    int row = 0, col = 0;

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (a[i][j] >= max)
            {
                max = a[i][j];
                row = i;
                col = j;
            }
        }
    }

    printf("\nМаксимальный элемент массива: %d\n", max);
    printf("Координаты: строка %d, столбец %d\n",
        row + 1, col + 1);
}

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int a[N][N];
    int b[N][N];

    // Заполнение исходного массива
    fillArray(a);

    printf("Исходный массив:\n");
    printArray(a);

    // Транспонирование
    transposeArray(a, b);

    printf("\nТранспонированный массив:\n");
    printArray(b);

    // Вычисления
    calculate(a);

    // Подсчет одинаковых соседних элементов
    countPairs(a);

    // Поиск максимального элемента
    findMax(a);

    return 0;
}
