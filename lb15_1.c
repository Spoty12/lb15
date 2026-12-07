
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int n, m, choice;
    double a[100][100];

    printf("Введите количество строк: ");
    scanf("%d", &n);

    printf("Введите количество столбцов: ");
    scanf("%d", &m);

    if (n < 2 || m < 2 || n > 100 || m > 100)
    {
        printf("Ошибка! Размеры массива должны быть от 2 до 100.\n");
        return 0;
    }

    printf("\nВыберите способ заполнения массива:\n");
    printf("1 - Сумма индексов элемента\n");
    printf("2 - Буква по номеру столбца\n");
    printf("3 - Первый индекс - целая часть, второй - дробная\n");
    printf("4 - Отношение номера элемента в строке к номеру столбца\n");
    printf("5 - Случайное вещественное число\n");
    printf("6 - Число, где единицы - номер строки, тысячи - номер столбца\n");

    printf("Ваш выбор: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 6)
    {
        printf("Неверный выбор!\n");
        return 0;
    }

    // Заполнение массива
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            switch (choice)
            {
            case 1:
                a[i][j] = i + j;
                break;

            case 2:
                a[i][j] = 'A' + j;
                break;

            case 3:
                a[i][j] = i + (j + 1) / 100.0;
                break;

            case 4:
                a[i][j] = (double)(j + 1) / (j + 1);
                break;

            case 5:
                a[i][j] = (double)rand() / RAND_MAX *
                    ((j + 1) - (i + 1)) + (i + 1);
                break;

            case 6:
                a[i][j] = (i + 1) + (j + 1) * 1000;
                break;
            }
        }
    }

    // Вывод массива
    printf("\nТаблица массива:\n\n");

    printf("     ");
    for (int j = 0; j < m; j++)
        printf("%10d", j + 1);

    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("%4d ", i + 1);

        for (int j = 0; j < m; j++)
        {
            if (choice == 2)
                printf("%10c", (char)a[i][j]);
            else
                printf("%10.2f", a[i][j]);
        }

        printf("\n");
    }

    // Вывод угловых элементов
    printf("\nУгловые элементы массива:\n");

    printf("Правый верхний угол: %.2f\n", a[0][m - 1]);
    printf("Левый нижний угол: %.2f\n", a[n - 1][0]);
    printf("Правый нижний угол: %.2f\n", a[n - 1][m - 1]);
    printf("Левый верхний угол: %.2f\n", a[0][0]);

    // Вторая строка
    printf("\nЭлемент второй строки: %.2f\n", a[1][0]);

    // Предпоследний столбец
    printf("Элемент предпоследнего столбца: %.2f\n",
        a[0][m - 2]);

    // Минимальный элемент в заданной строке
    int row;
    printf("\nВведите номер строки для поиска минимума: ");
    scanf("%d", &row);

    if (row >= 1 && row <= n)
    {
        double min = a[row - 1][0];

        for (int j = 1; j < m; j++)
        {
            if (a[row - 1][j] < min)
                min = a[row - 1][j];
        }

        printf("Минимальный элемент строки: %.2f\n", min);
    }
    else
        printf("Неверный номер строки!\n");

    // Максимальный элемент в указанном столбце
    int col;
    printf("\nВведите номер столбца для поиска максимума: ");
    scanf("%d", &col);

    if (col >= 1 && col <= m)
    {
        double max = a[0][col - 1];

        for (int i = 1; i < n; i++)
        {
            if (a[i][col - 1] > max)
                max = a[i][col - 1];
        }

        printf("Максимальный элемент столбца: %.2f\n", max);
    }
    else
        printf("Неверный номер столбца!\n");

    // Поиск заданного значения на диагонали
    double value;
    int found = 0;

    printf("\nВведите значение для поиска на диагонали: ");
    scanf("%lf", &value);

    for (int i = 0; i < n && i < m; i++)
    {
        if (a[i][i] == value)
        {
            printf("Элемент найден на диагонали: строка %d, столбец %d\n",
                i + 1, i + 1);
            found = 1;
        }
    }

    if (!found)
        printf("Значение на диагонали не найдено.\n");

    return 0;
}
