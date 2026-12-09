#include <stdio.h>

int main()
{
    for (int i = 0; i < 3; i++)
    {
        printf("*****");
        printf("\n");
    }
    printf("\n");

    int temp = 0;
    for (int i = 0; i < 5; i++)
    {
        if (temp % 2 == 0)
        {
            printf("******");
            printf("\n");
            temp++;
            continue;
        }
        temp++;
        printf("****");
        printf("\n");
    }
    printf("\n");

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    for (int i = 5; i < 0; i--)
    {
        for (int j = 0; j <= i; j++)
        {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < i; j += 2)
        {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}