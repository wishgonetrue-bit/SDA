#include <stdio.h>
#include <stdlib.h>

#define MAX_M 10
#define MAX_N 10

#define LOW 0.0         // шукаємо будь-яке число з [LOW, HIGH]
#define HIGH 5.0

int read_matrix(const char *file, double A[MAX_M][MAX_N], int *m, int *n)
{
    FILE *f = fopen(file, "r");
    if (f == NULL)
    {
        printf("ERR: can't open file %s\n", file);
        return EXIT_FAILURE;
    }

    if (fscanf(f, "%d %d", m, n) != 2 ||
        *m < 1 || *m > MAX_M || *n < 1 || *n > MAX_N)
    {
        printf("ERR: wrong matrix size\n");
        fclose(f);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < *m; i++)
        for (int j = 0; j < *n; j++)
            if (fscanf(f, "%lf", &A[i][j]) != 1)
            {
                printf("ERR: not enough elements in file\n");
                fclose(f);
                return EXIT_FAILURE;
            }

    fclose(f);
    return EXIT_SUCCESS;
}

void print_matrix(double A[MAX_M][MAX_N], int m, int n)
{
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%7.1f", A[i][j]);
        printf("\n");
    }
}

// Алгоритм №2 у першому рядку (рядок 0), впорядкованому за незбільшенням.
// Шукаємо найлівіший елемент, що <= HIGH, потім перевіряємо, чи він >= LOW.
int search_first_row(double A[MAX_M][MAX_N], int n, int *steps)
{
    int L = 0, R = n - 1, i;
    *steps = 0;

    while (L < R)
    {
        i = (L + R) / 2;
        (*steps)++;
        if (A[0][i] > HIGH)
            L = i + 1;
        else
            R = i;
    }

    if (A[0][L] >= LOW && A[0][L] <= HIGH)
        return L;
    return -1;
}

// Те саме для останнього стовпчика (стовпчик n-1), рухаємось по рядках.
int search_last_col(double A[MAX_M][MAX_N], int m, int n, int *steps)
{
    int L = 0, R = m - 1, i;
    *steps = 0;

    while (L < R)
    {
        i = (L + R) / 2;
        (*steps)++;
        if (A[i][n - 1] > HIGH)
            L = i + 1;
        else
            R = i;
    }

    if (A[L][n - 1] >= LOW && A[L][n - 1] <= HIGH)
        return L;
    return -1;
}

int main(void)
{
    double A[MAX_M][MAX_N];
    int m, n, pos, steps;
    char file[128];

    printf("File: ");
    scanf("%127s", file);

    if (read_matrix(file, A, &m, &n) == EXIT_FAILURE)
        return EXIT_FAILURE;

    printf("Matrix %dx%d:\n", m, n);
    print_matrix(A, m, n);
    printf("\n");

    pos = search_first_row(A, n, &steps);
    if (pos != -1)
        printf("First row:   found A[0][%d] = %.1f", pos, A[0][pos]);
    else
        printf("First row:   no numbers from [%.0f, %.0f]", LOW, HIGH);
    printf("  (steps: %d)\n", steps);

    pos = search_last_col(A, m, n, &steps);
    if (pos != -1)
        printf("Last column: found A[%d][%d] = %.1f",
               pos, n - 1, A[pos][n - 1]);
    else
        printf("Last column: no numbers from [%.0f, %.0f]", LOW, HIGH);
    printf("  (steps: %d)\n", steps);

    return EXIT_SUCCESS;
}
