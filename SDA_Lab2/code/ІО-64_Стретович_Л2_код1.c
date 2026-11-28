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

    t = (1 + x) * (1 + x);          // (1+x)^2 рахуємо один раз
    ops += 4;

    ops += 1;                       // i = 1
    for (int i = 1; i <= n; i++)
    {
        ops += 1;                   // i <= n

        sum = 0;
        ops += 2;                   // sum = 0, j = 1
        for (int j = 1; j <= i; j++)
        {
            sum += 4*j - 1;
            ops += 6;               // j <= i, 4*j, -1, +, =, j++
        }
        ops += 1;                   // j <= i (вихід з циклу)

        P *= 1 - t / (4*sum);
        ops += 6;                   // 4*sum, /, 1-, *, =, i++
    }
    ops += 1;                       // i <= n (вихід з циклу)

    P = sqrt(2) * P;
    ops += 3;                       // sqrt, *, =

    printf("P = %.7lf\n", P);
    printf("operations: %lld\n", ops);

    return 0;
}
