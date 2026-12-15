# 17lab
```c
// arr.h
double f(double x);
double* fill(double *a, int n);
double* sqr(double *a, int n);
int print(double *a, int n);
int range(const int *a, int n, int lo, int hi);
void var14(double *a, int n);
void lab13(void);
double sum(double *a, int b, int e);
int find(double *a, int n, double x);
double maxr(double *a, int k, int m);
int delk(double *a, int n, int k);
int insk(double *a, int *n, int k, double v);
```

```c
// arr.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arr.h"

double f(double x) {
    return x * x - 3.0;
}

double* fill(double *a, int n) {
    double s = -5.0, e = 5.0;
    for (int i = 0; i < n; i++)
        a[i] = f(s + i * (e - s) / (n - 1));
    return a;
}

double* sqr(double *a, int n) {
    double *b = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++)
        b[i] = a[i] * a[i];
    return b;
}

int print(double *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%8.3f ", a[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    printf("\n");
    return 0;
}

int range(const int *a, int n, int lo, int hi) {
    if (lo > hi) {
        int t = lo;
        lo = hi;
        hi = t;
    }
    int c = 0;
    for (int i = 0; i < n; i++)
        if (a[i] >= lo && a[i] <= hi) c++;
    return c;
}

void var14(double *a, int n) {
    double mx = a[0];
    int mi = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > mx) {
            mx = a[i];
            mi = i;
        }
    int c = 0;
    for (int i = 0; i < mi; i++)
        if (a[i] > 0) c++;
    printf("max = %.3f, index = %d\n", mx, mi);
    printf("positive before max = %d\n", c);
}

void lab13(void) {
    float A[10], t;
    for (int i = 0; i < 10; i++) {
        printf("a[%d] = ", i + 1);
        scanf("%f", &t);
        A[i] = t;
    }
    printf("index  input  new\n");
    for (int i = 0; i < 10; i++)
        printf("%d  %.3f  %.3f\n", i + 1, A[i], A[i] * A[i]);
}

double sum(double *a, int b, int e) {
    double s = 0;
    for (int i = b; i <= e; i++) s += a[i];
    return s;
}

int find(double *a, int n, double x) {
    for (int i = 0; i < n; i++)
        if (fabs(a[i] - x) < 1e-9) return i;
    return -1;
}

double maxr(double *a, int k, int m) {
    double mx = a[k];
    for (int i = k + 1; i <= m; i++)
        if (a[i] > mx) mx = a[i];
    return mx;
}

int delk(double *a, int n, int k) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if ((i + 1) % k != 0) a[c++] = a[i];
    return c;
}

int insk(double *a, int *n, int k, double v) {
    int m = *n;
    for (int i = m; i > 0; i--) {
        if (i % k == 0) {
            for (int j = m; j > i; j--) a[j] = a[j - 1];
            a[i] = v;
            m++;
        }
    }
    *n = m;
    return m;
}
```

```c
// main.c
#include <stdio.h>
#include <stdlib.h>
#include "arr.h"

int main(void) {
    lab13();

    int n1 = 100;
    double *a1 = malloc(n1 * sizeof(double));
    fill(a1, n1);

    double sp = 0, sn = 0;
    int cp = 0, cn = 0;
    for (int i = 0; i < n1; i++) {
        if (a1[i] > 0) { sp += a1[i]; cp++; }
        else if (a1[i] < 0) { sn += a1[i]; cn++; }
    }
    printf("sum+ = %.3f, sum- = %.3f\n", sp, sn);
    printf("cnt+ = %d, cnt- = %d\n", cp, cn);
    printf("avg+ = %.3f\n", cp ? sp / cp : 0.0);

    int n;
    printf("size: ");
    scanf("%d", &n);

    double *a = malloc((n * 2 + 10) * sizeof(double));
    fill(a, n);
    print(a, n);

    var14(a, n);
    printf("sum 1..3 = %.3f\n", sum(a, 1, 3));
    printf("find 2.0 = %d\n", find(a, n, 2.0));
    printf("max 1..3 = %.3f\n", maxr(a, 1, 3));

    double *b = sqr(a, n);
    print(b, n);

    n = delk(a, n, 3);
    print(a, n);

    insk(a, &n, 2, -999.0);
    print(a, n);

    int ia[] = {1, 5, 3, 8, 2, 9, 4, 7};
    printf("range = %d\n", range(ia, 8, 6, 2));

    free(a1);
    free(a);
    free(b);
    return 0;
}
```

```c
// tests/test.c
#include <stdio.h>
#include "../src/arr.h"

int main(void) {
    double a[] = {1, -2, 3, 4, -5};
    printf("%.3f\n", sum(a, 0, 4));
    printf("%d\n", find(a, 5, 3));
    printf("%d\n", find(a, 5, 9));
    printf("%.3f\n", maxr(a, 0, 2));

    int b[] = {1, 2, 3, 4, 5};
    printf("%d\n", range(b, 5, 2, 4));
    printf("%d\n", range(b, 5, 4, 2));

    int n = 5;
    n = delk(a, n, 2);
    printf("%d\n", n);

    insk(a, &n, 2, -999);
    printf("%d %.3f\n", n, a[1]);

    return 0;
}
```

```makefile
CC=gcc
CFLAGS=-Wall -I./src
L=-lm

all:
	$(CC) $(CFLAGS) src/main.c src/arr.c $(L) -o app

test:
	$(CC) $(CFLAGS) tests/test.c src/arr.c $(L) -o test
	./test

clean:
	rm -f app test
```

```markdown
# lab-arrays

Вариант 14 (п. 2 из 12).

Файлы: `src/arr.h`, `src/arr.c`, `src/main.c`, `tests/test.c`

Функции: `fill`, `sqr`, `print`, `var14`, `range`, `sum`, `find`, `maxr`, `delk`, `insk`

Запуск: `make` -> `./app`
Тесты: `make test`
```
