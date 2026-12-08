#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

double* full_elements(double* ptr_array, int size);
int     put_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
void task1();
void task2();
int  delete_k(double* ptr_arr, int size, int k);
int  delete_above_a(double* ptr_arr, int size, double A);
int  insert_after_last_neg(double* ptr_arr, int size, double value);

int main()
{
    setlocale(LC_ALL, "RUS");
    task1();
    task2();
    return 0;
}

double* full_elements(double* ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++)
    {
        printf("array[%d] = ", i);
        scanf("%lf", &ptr_array[i]);
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int size)
{
    int i;
    printf("Массив: ");
    for (i = 0; i < size; i++)
        printf("%.2f ", ptr_array[i]);
    printf("\n");
    return size;
}

double* calc_elements(double* ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++)
        ptr_array[i] *= 2.0;
    return ptr_array;
}

void task1()
{
    double* ptr_array = NULL;
    double* ptr_result = NULL;
    int size;

    printf("\n=== ЗАДАНИЕ 1. Динамический массив ===\n");
    printf("Введите размер массива > ");
    scanf("%d", &size);
    if (size < 1)
    {
        puts("error");
        return;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) { puts("error"); return; }

    ptr_result = (double*)malloc(size * sizeof(double));
    if (ptr_result == NULL) { puts("error"); free(ptr_array); return; }

    full_elements(ptr_array, size);
    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    {
        int i;
        for (i = 0; i < size; i++)
            ptr_result[i] = ptr_array[i] * 2.0;
    }
    printf("\nРезультат преобразования (новый массив):\n");
    put_elements(ptr_result, size);

    free(ptr_array);
    free(ptr_result);
}

void task2()
{
    double* ptr_arr = NULL;
    int size, i, newSize, k;
    double A;

    printf("\n=== ЗАДАНИЕ 2. Динамический массив [-1..1] ===\n");
    printf("Введите размер массива > ");
    scanf("%d", &size);
    if (size < 1) { puts("error"); return; }

    ptr_arr = (double*)malloc(size * sizeof(double));
    if (ptr_arr == NULL) { puts("error"); return; }

    srand((unsigned)time(NULL));
    for (i = 0; i < size; i++)
        ptr_arr[i] = -1.0 + 2.0 * rand() / (double)RAND_MAX;

    printf("\nИсходный массив:\n");
    put_elements(ptr_arr, size);

    printf("\nВведите индекс удаляемого элемента (0..%d) > ", size - 1);
    scanf("%d", &k);
    if (k >= 0 && k < size)
    {
        newSize = delete_k(ptr_arr, size, k);
        size = newSize;
        printf("После удаления элемента с индексом %d:\n", k);
        put_elements(ptr_arr, size);
    }
    else
        printf("Некорректный индекс!\n");

    printf("\nВведите A (удалить элементы > A) > ");
    scanf("%lf", &A);
    size = delete_above_a(ptr_arr, size, A);
    printf("После удаления элементов > %.2f:\n", A);
    put_elements(ptr_arr, size);

    size = insert_after_last_neg(ptr_arr, size, -999.0);
    printf("\nПосле вставки -999 после последнего отрицательного:\n");
    put_elements(ptr_arr, size);

    free(ptr_arr);
}

int delete_k(double* ptr_arr, int size, int k)
{
    int n = size - 1;
    int i;
    for (i = k; i < size - 1; i++)
        ptr_arr[i] = ptr_arr[i + 1];
    return n;
}

int delete_above_a(double* ptr_arr, int size, double A)
{
    int i, j = 0;
    for (i = 0; i < size; i++)
    {
        if (ptr_arr[i] <= A)
        {
            ptr_arr[j] = ptr_arr[i];
            j++;
        }
    }
    return j;
}

int insert_after_last_neg(double* ptr_arr, int size, double value)
{
    int i, pos = -1;
    for (i = 0; i < size; i++)
        if (ptr_arr[i] < 0) pos = i;

    if (pos == -1)
    {
        printf("Отрицательных элементов нет — вставка не выполнена.\n");
        return size;
    }

    for (i = size; i > pos + 1; i--)
        ptr_arr[i] = ptr_arr[i - 1];

    ptr_arr[pos + 1] = value;
    return size + 1;
}