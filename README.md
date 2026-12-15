# 17lab
Поменял имена файлов обратно на arr.h, arr.c, main.c, а названия функций оставил как в задании.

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

    printf("max = %.3f index = %d\n", max_val, max_index);
    printf("positive before max = %d\n", positive_count);
}

void task1_lab13(void) {
    float A[N], temp;
    for (int i = 0; i < N; i++) {
        printf("a[%d] = ", i + 1);
        scanf("%f", &temp);
        A[i] = temp;
    }

    float B[N];
    for (int i = 0; i < N; i++) B[i] = A[i] * A[i];

    printf("index  input  new\n");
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

    printf("arr100\n");
    printf("sum_pos = %.3f\n", sum_pos);
    printf("sum_neg = %.3f\n", sum_neg);
    printf("count_pos = %d\n", count_pos);
    printf("count_neg = %d\n", count_neg);
    printf("avg_pos = %.3f\n", avg_pos);

    int size;
    printf("size: ");
    scanf("%d", &size);

    double *ptr_array = malloc((size * 2 + 10) * sizeof(double));
    full_elements(ptr_array, size);
    put_elements(ptr_array, size);

    solve_variant_14(ptr_array, size);
    printf("sum 1..3 = %.3f\n", sum_elements(ptr_array, 1, 3));
    printf("find 2.0 = %d\n", find_element(ptr_array, size, 2.0));
    printf("max 1..3 = %.3f\n", max_in_range(ptr_array, 1, 3));

    double *new_array = calc_elements(ptr_array, size);
    put_elements(new_array, size);

    size = delete_every_k(ptr_array, size, 3);
    put_elements(ptr_array, size);

    insert_after_every_k(ptr_array, &size, 2, -999.0);
    put_elements(ptr_array, size);

    free(arr100);
    free(ptr_array);
    free(new_array);
    return 0;
}
```

