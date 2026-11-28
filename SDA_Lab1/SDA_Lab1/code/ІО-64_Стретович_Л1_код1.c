#include <stdio.h>

int main(void)
{
    double x, y = 0;
    int exists = 1;

    printf("x: ");
    scanf("%lf", &x);

    if (x > 5)
    {
        if (x > 10)
            y = x*x - 3;
        else
            exists = 0;
    }
    else if (x > 0)
        y = x*x*x - 5*x*x;
    else if (x >= -20)
        exists = 0;
    else if (x >= -32)
        y = x*x - 3;
    else
        exists = 0;

    if (exists)
        printf("y = %lf\n", y);
    else
        printf("y(x) doesn't exist for this x\n");

    return 0;
}
