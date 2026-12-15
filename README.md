# 17lab
Добавил диалог с пользователем: теперь программа сама спрашивает, что делать, и запрашивает параметры (k, индексы, искомое число), а не делает всё подряд молча. Названия функций не менял.

arr.h

```c
double func_value(double x);
double* full_elements(double *ptr_array, int n);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);
void solve_variant_14(double *ptr_array, int size);
void task1_lab13(void);
double sum_elements(double *ptr_array, int begin, int end);
int find_element(double *ptr_array, int n, double element);
double max_in_range(double *ptr_array, int k, int m);
int delete_every_k(double *ptr_arr, int size, int k);
int insert_after_every_k(double *ptr_arr, int *size, int k, double val);
```

arr.c

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arr.h"

#define N 10

double func_value(double x) {
    return x * x - 3.0;
}

double* full_elements(double *ptr_array, int n) {
    double start = -5.0, end = 5.0;
    for (int i = 0; i < n; i++)
        ptr_array[i] = func_value(start + i * (end - start) / (n - 1));
    return ptr_array;
}

double* calc_elements(double *ptr_array, int size) {
    double *new_array = malloc(size * sizeof(double));
    for (int i = 0; i < size; i++)
        new_array[i] = ptr_array[i] * ptr_array[i];
    return new_array;
}

int put_elements(double *ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%8.3f ", ptr_array[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    printf("\n");
    return 0;
}

void solve_variant_14(double *ptr_array, int size) {
    double max_val = ptr_array[0];
    int max_index = 0;
    for (int i = 1; i < size; i++) {
        if (ptr_array[i] > max_val) {
            max_val = ptr_array[i];
            max_index = i;
        }
    }
    int positive_count = 0;
    for (int i = 0; i < max_index; i++)
        if (ptr_array[i] > 0) positive_count++;

    printf("максимум = %.3f (индекс %d)\n", max_val, max_index);
    printf("положительных до максимума = %d\n", positive_count);
}

void task1_lab13(void) {
    float A[N], temp;
    printf("\n=== Задание 1 (Лаб 13) ===\n");
    for (int i = 0; i < N; i++) {
        printf("a[%d] = ", i + 1);
        scanf("%f", &temp);
        A[i] = temp;
    }

    float B[N];
    for (int i = 0; i < N; i++) B[i] = A[i] * A[i];

    printf("индекс  исходное  новое\n");
    for (int i = 0; i < N; i++)
        printf("%d  %.3f  %.3f\n", i + 1, A[i], B[i]);
}

double sum_elements(double *ptr_array, int begin, int end) {
    double sum = 0.0;
    for (int i = begin; i <= end; i++) sum += ptr_array[i];
    return sum;
}

int find_element(double *ptr_array, int n, double element) {
    for (int i = 0; i < n; i++)
        if (fabs(ptr_array[i] - element) < 1e-9) return i;
    return -1;
}

double max_in_range(double *ptr_array, int k, int m) {
    double max_val = ptr_array[k];
    for (int i = k + 1; i <= m; i++)
        if (ptr_array[i] > max_val) max_val = ptr_array[i];
    return max_val;
}

int delete_every_k(double *ptr_arr, int size, int k) {
    int new_size = 0;
    for (int i = 0; i < size; i++)
        if ((i + 1) % k != 0) ptr_arr[new_size++] = ptr_arr[i];
    return new_size;
}

int insert_after_every_k(double *ptr_arr, int *size, int k, double val) {
    int n = *size;
    for (int i = n; i > 0; i--) {
        if (i % k == 0) {
            for (int j = n; j > i; j--) ptr_arr[j] = ptr_arr[j - 1];
            ptr_arr[i] = val;
            n++;
        }
    }
    *size = n;
    return n;
}
```

main.c

```c
#include <stdio.h>
#include <stdlib.h>
#include "arr.h"

int main(void) {
    task1_lab13();

    printf("\n=== Задание 2 (Лаб 13): 100 элементов ===\n");
    int size100 = 100;
    double *arr100 = malloc(size100 * sizeof(double));
    full_elements(arr100, size100);

    double sum_pos = 0.0, sum_neg = 0.0;
    int count_pos = 0, count_neg = 0;
    for (int i = 0; i < size100; i++) {
        if (arr100[i] > 0) {
            sum_pos += arr100[i];
            count_pos++;
        } else if (arr100[i] < 0) {
            sum_neg += arr100[i];
            count_neg++;
        }
    }
    double avg_pos = (count_pos > 0) ? (sum_pos / count_pos) : 0.0;

    printf("массив arr100\n");
    printf("сумма положительных = %.3f\n", sum_pos);
    printf("сумма отрицательных = %.3f\n", sum_neg);
    printf("число положительных = %d\n", count_pos);
    printf("число отрицательных = %d\n", count_neg);
    printf("среднее положительных = %.3f\n", avg_pos);

    printf("\n=== Задание 1 (Лаб 14): динамический массив ===\n");
    int size;
    printf("Введите размер массива: ");
    scanf("%d", &size);

    double *ptr_array = malloc((size * 2 + 10) * sizeof(double));
    full_elements(ptr_array, size);

    printf("Исходный массив:\n");
    put_elements(ptr_array, size);

    printf("\n=== Вариант 14 ===\n");
    solve_variant_14(ptr_array, size);

    int b, e;
    printf("\nВведите begin и end для суммы: ");
    scanf("%d %d", &b, &e);
    printf("Сумма = %.3f\n", sum_elements(ptr_array, b, e));

    double x;
    printf("Введите число для поиска: ");
    scanf("%lf", &x);
    int idx = find_element(ptr_array, size, x);
    if (idx == -1) printf("Элемент не найден\n");
    else printf("Найден на позиции %d\n", idx);

    int k, m;
    printf("Введите границы K и M для максимума: ");
    scanf("%d %d", &k, &m);
    printf("Максимум = %.3f\n", max_in_range(ptr_array, k, m));

    printf("\n=== Преобразование (квадрат) ===\n");
    double *new_array = calc_elements(ptr_array, size);
    put_elements(new_array, size);

    int kdel;
    printf("\nВведите k для удаления каждого k-го элемента: ");
    scanf("%d", &kdel);
    size = delete_every_k(ptr_array, size, kdel);
    printf("После удаления:\n");
    put_elements(ptr_array, size);

    int kins;
    printf("\nВведите k для вставки -999 после каждого k-го: ");
    scanf("%d", &kins);
    insert_after_every_k(ptr_array, &size, kins, -999.0);
    printf("После вставки:\n");
    put_elements(ptr_array, size);

    free(arr100);
    free(ptr_array);
    free(new_array);
    return 0;
}
```

