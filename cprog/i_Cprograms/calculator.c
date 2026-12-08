#include <stdio.h>
int main()
{
    double a, b;
    char semn;
    scanf("%lf %s %lf", &a, &semn, &b);
    if ((semn != '+') && (semn != '-') && (semn != '*') && (semn != '/'))
    {
        printf("ERROR");
        return 0;
    }
    if (semn == '/' && b == 0)
    {
        printf("NOT SUPPORTED");
        return 0;
    }

    if (semn == '+')
    {
        printf("%lf", a + b);
        return 0;
    }

    if (semn == '-')
    {
        printf("%lf", a - b);
        return 0;
    }

    if (semn == '*')
    {
        printf("%lf", a * b);
        return 0;
    }

    if (semn == '/')
    {
        printf("%lf", a / b);
        return 0;
    }
    return 0;
}