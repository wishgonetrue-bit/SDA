#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 7
#define N 9

long long comparisons = 0;  // порівняння елементів при двійковому пошуку
long long moves = 0;        // зсуви елементів вправо

//     Заповнення матриці для трьох випадків

void fill_sorted(int A[M][N])           // вже за незбільшенням
{
    for (int i = 0; i < M; i++)
    {
        A[i][0] = 90 + rand() % 10;
        for (int j = 1; j < N; j++)
            A[i][j] = A[i][j - 1] - rand() % 12;
    }
}

void fill_random(int A[M][N])
{
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            A[i][j] = rand() % 100;
}

void fill_reversed(int A[M][N])         // за незменшенням (навпаки)
{
    for (int i = 0; i < M; i++)
    {
        A[i][0] = rand() % 10;
        for (int j = 1; j < N; j++)
            A[i][j] = A[i][j - 1] + rand() % 12;
    }
}

void print_matrix(int A[M][N])
{
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%4d", A[i][j]);
        printf("\n");
    }
}

//     Алгоритм №4 методу вставки (з двійковим пошуком), за незбільшенням

void sort_row(int A[M][N], int row)
{
    int x, L, R, mid;

    for (int i = 1; i < N; i++)
    {
        x = A[row][i];
        L = 0;
        R = i;

        // шукаємо місце для x серед вже відсортованих A[row][0..i-1]
        while (L < R)
        {
            mid = (L + R) / 2;
            comparisons++;
            if (A[row][mid] >= x)
                L = mid + 1;        // >= щоб рівні елементи не міняли порядок
            else
                R = mid;
        }

        // зсуваємо елементи L..i-1 на одну позицію вправо
        for (int j = i; j > L; j--)
        {
            A[row][j] = A[row][j - 1];
            moves++;
        }
        A[row][L] = x;
    }
}

int main(void)
{
    int A[M][N];
    int choice;

    srand(time(NULL));

    printf("1 - sorted, 2 - random, 3 - reversed\n");
    printf("Choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        fill_sorted(A);
    else if (choice == 2)
        fill_random(A);
    else if (choice == 3)
        fill_reversed(A);
    else
    {
        printf("ERR: wrong choice\n");
        return EXIT_FAILURE;
    }

    printf("\nBefore:\n");
    print_matrix(A);

    for (int i = 0; i < M; i++)
        sort_row(A, i);

    printf("\nAfter:\n");
    print_matrix(A);

    printf("\nComparisons: %lld\n", comparisons);
    printf("Moves: %lld\n", moves);

    return EXIT_SUCCESS;
}
