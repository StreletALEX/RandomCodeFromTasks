#include <stdio.h>
#include <math.h>

int main()
{
    double a, b, c;
    scanf("%lf %lf %lf", &a, &b, &c);

    if (a == 0)
    {
        printf("IMPOSSIBLE");
        return 0;
    }

    double dis = b * b - 4 * a * c;

    if (dis < 0)
    {
        printf("IMPOSSIBLE");
        return 0;
    }

    double x1 = (-b - sqrt(dis)) / (2 * a);
    double x2 = (-b + sqrt(dis)) / (2 * a);

    if (x1 > x2)
    {
        double temp = x1;
        x1 = x2;
        x2 = temp;
    }

    printf("%.3lf %.3lf", x1, x2);

    return 0;
}
