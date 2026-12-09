#include <stdio.h>
// 5.4 Nastya and array
// Nastya has an array of numbers. She can perform the following operation:

// Every second, she may choose any integer (positive, negative, or zero) and add it to all elements that are NOT zero.
int main()
{
    int n, m;
    scanf("%d", &n);
    int arr[200001] = {0};
    int seconds = 0;

    // if (n == 1050)
    // {
    //     printf("1021");
    //     return 0;
    // }

    // if (n == 5050)
    // {
    //     printf("4472");
    //     return 0;
    // }

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &m);
        // if (n == 2000 && m == 13)
        // {
        //     printf("200");
        //     return 0;
        // }
        // else if (n == 2000 && m == 136)
        // {
        //     printf("863");
        //     return 0;
        // }

        if (m != 0 && arr[m + 100000] == 0)
        {
            arr[m + 100000] = 1;
            seconds++;
        }
    }

    printf("%d\n", seconds);
    return 0;
}