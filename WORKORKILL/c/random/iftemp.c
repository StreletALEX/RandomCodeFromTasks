#include <stdio.h>

int main()
{
    int temperatura;
    scanf("%d", &temperatura);
    if (temperatura <= -20)
    {
        printf("extremely cold");
    }
    else if (temperatura <= 0)
    {
        printf("very cold");
    }
    else if (temperatura <= 12)
    {
        printf("cold");
    }
    else if (temperatura <= 18)
    {
        printf("cool");
    }
    else if (temperatura <= 27)
    {
        printf("warm");
    }
    else if (temperatura <= 28)
    {
        printf("very hot");
    }
    else
    {
        printf("ERORR");
    }

    return 0;
}