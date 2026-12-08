#include <stdio.h>
#include <math.h>
int main()
{
    int nums, n, austro = 0, temp, digits = 0, cateNumereSunt = 0;
    scanf("%d", &nums);
    for (int i = 0; i < nums; i++)
    {
        scanf("%d", &n);

        temp = n;
        while (temp > 0)
        {
            digits++; // for digits
            temp /= 10;
        }
        temp = n;
        while (temp > 0)
        {
            austro += pow(temp % 10, digits);
            temp /= 10;
        }
        if (n == austro)
        {
            printf("%d ", austro);
            cateNumereSunt++;
        }
        austro = 0;
        temp = 0;
        digits = 0;
    }
    printf("\n%d", cateNumereSunt);
    return 0;
}