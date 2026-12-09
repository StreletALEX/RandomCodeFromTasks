#include <stdio.h>
#include <math.h>

int main()
{
    double y, x, res;
    scanf("%lf %lf", &x, &y);
    res = (1.0 / 3.0) * (sqrt(exp(x) + x + pow(x, y) - sqrt(y)));
    printf("%0.2lf", res);
    return 0;
}