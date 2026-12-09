#include <stdio.h>

int main()
{

    int a;
    scanf("%d", &a);
    if (a == 1 || a == 2 || a == 3 || a == 4)
    {
        printf("insuficient");
    }
    else if (a == 5 || a == 6)
    {
        printf("suficient");
    }
    else if (a == 7 || a == 8)
    {
        printf("bine");
    }
    else if (a == 9)
    {
        printf("foarte bine");
    }
    else if (a == 10)
    {
        printf("excelent");
    }
    else
        printf("ERROR");

    return 0;
}