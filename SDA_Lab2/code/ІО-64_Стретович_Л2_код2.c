#include <stdio.h>
#include <math.h>

int main(void)
{
    int n;
    double x, t, sum, P;
    long long ops = 0;

    printf("n: ");
    scanf("%d", &n);

    x = 2.0;
    P = 1.0;
    ops += 2;

    t = (1 + x) * (1 + x);
    ops += 4;

    sum = 0;                        // сума (4j-1), накопичується в циклі
    ops += 1;

    ops += 1;                       // i = 1
    for (int i = 1; i <= n; i++)
    {
        sum += 4*i - 1;             // sum(i) = sum(i-1) + (4i-1)
        P *= 1 - t / (4*sum);
        ops += 11;                  // i <= n, i++, 4 на sum, 5 на P
    }
    ops += 1;                       // i <= n (вихід з циклу)

    P = sqrt(2) * P;
    ops += 3;

    printf("P = %.7lf\n", P);
    printf("operations: %lld\n", ops);

    return 0;
}
