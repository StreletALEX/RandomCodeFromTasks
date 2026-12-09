#include <stdio.h>
#include <math.h>
int main()
{
    int seat, cl;
    double res;
    char row;
    scanf("%d", &seat);
    scanf(" %c", &row);
    scanf("%d", &cl);
    if (cl < 0)
    {
        cl *= -1;
    }

    res = 80 + pow(5, (4 - cl));
    printf("Place: %c %d %0.0lf$", row, seat, res * 0.85);

    return 0;
}