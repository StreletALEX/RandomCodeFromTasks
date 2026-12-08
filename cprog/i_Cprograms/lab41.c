#include <stdio.h>

int main()
{
    int a, sum = 0, temp;
    scanf("%d", &a);

    if (a > 10) // sum for first 10 GB
    {
        sum += 50;
        a -= 10;
    }
    else // sum for <10GB
    {
        sum += a * 5;
        a = 0;
    }

    if (a > 10) // sum for 10 - 20 GB
    {
        sum += 30;
        a -= 10;
    }
    else // sum for <20Gb
    {
        sum += a * 3;
        a = 0;
    }
    sum += a;
    printf("%d lei", sum);

    return 0;
}