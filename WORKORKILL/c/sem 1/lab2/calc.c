#include <stdio.h>
// Create a calculator program. The calculator works with real numbers and supports the following operations (+, -, *, /).
//   The result of the calculation is displayed on the screen, rounded to 6 decimal places. If there is a division by zero, display NOT SUPPORTED.
//    If an operation that is not in the list of available operations is attempted, display ERROR. Use the switch case construction.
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