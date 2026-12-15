#include <stdio.h>
#include <stdlib.h>

#define N 10

double func_value(double x);
double* full_elements(double *ptr_array, int size);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);
int countInRange(const int *a, int n, int low, int high);
void solve_variant_14(double *ptr_array, int size);
void task1_lab13();

int main() {
    task1_lab13();

    int size100 = 100;
    double *arr100 = (double*)malloc(size100 * sizeof(double));
    if (arr100 == NULL) {
        puts("ошибка");
        return -1;
    }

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

    printf("массив: arr100\n");
    printf("сумма положительных = %.3f\n", sum_pos);
    printf("сумма отрицательных = %.3f\n", sum_neg);
    printf("число положительных = %d\n", count_pos);
    printf("число отрицательных = %d\n", count_neg);
    printf("среднее положительных = %.3f\n", avg_pos);

    int size;
    printf("размер массива: ");
    scanf("%d", &size);

    double *ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("ошибка");
        return -1;
    }

    full_elements(ptr_array, size);
    put_elements(ptr_array, size);

    solve_variant_14(ptr_array, size);

    double *new_array = calc_elements(ptr_array, size);
    put_elements(new_array, size);

    int int_arr[] = {1, 5, 3, 8, 2, 9, 4, 7};
    int n_int = sizeof(int_arr) / sizeof(int_arr[0]);
    int low = 6, high = 2;

    int count = countInRange(int_arr, n_int, low, high);
    printf("количество в диапазоне = %d\n", count);

    free(arr100);
    free(ptr_array);
    free(new_array);

    return 0;
}

double func_value(double x) {
    return x * x - 3.0;
}

double* full_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;

    double start = -5.0;
    double end = 5.0;
    double step = (end - start) / (size - 1);

    for (int i = 0; i < size; i++) {
        ptr_array[i] = func_value(start + i * step);
    }
    return ptr_array;
}

double* calc_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;

    double *new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        new_array[i] = ptr_array[i] * ptr_array[i];
    }
    return new_array;
}

int put_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return -1;

    for (int i = 0; i < size; i++) {
        printf("%8.3f ", ptr_array[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    printf("\n");
    return 0;
}

int countInRange(const int *a, int n, int low, int high) {
    if (low > high) {
        int temp = low;
        low = high;
        high = temp;
    }

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] >= low && a[i] <= high) {
            count++;
        }
    }
    return count;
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
    for (int i = 0; i < max_index; i++) {
        if (ptr_array[i] > 0) {
            positive_count++;
        }
    }

    printf("максимум = %.3f индекс = %d\n", max_val, max_index);
    printf("положительных до максимума = %d\n", positive_count);
}

void task1_lab13() {
    float A[N];
    float temp;

    for (int i = 0; i < N; i++) {
        printf("a[%d] = ", i + 1);
        scanf("%f", &temp);
        A[i] = temp;
    }

    float B[N];
    for (int i = 0; i < N; i++) {
        B[i] = A[i] * A[i];
    }

    printf("индекс  исходное  новое\n");
    for (int i = 0; i < N; i++) {
        printf("%d  %.3f  %.3f\n", i + 1, A[i], B[i]);
    }
}
