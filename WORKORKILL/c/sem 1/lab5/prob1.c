#include <stdio.h>
// 9.1 - Equal 2D Arrays

// To create a program that checks if two 2D arrays are equal.

// Two arrays will be considered equal if all elements in the arrays are the same.

// Format of the input is:

// First line : size of first array: N M

// Next N lines: the content of the array 1

// Size of the array 2: N2 M2

// Next N2 lines: the content of the array 2
int main()
{
    int a, b, a2, b2;
    scanf("%d%d", &a, &b);
    int arr[a][b];

    // array 1
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    // if sizze are different
    scanf("%d%d", &a2, &b2);
    if ((a != a2) || (b != b2))
    {
        printf("NO");
        return 0;
    }
    int arr1[a][b];

    // arr 2 and if elements are different
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            scanf("%d", &arr1[i][j]);

            if (arr[i][j] != arr1[i][j])
            {
                printf("NO");
                return 0;
            }
        }
    }

    printf("YES");
    return 0;
}