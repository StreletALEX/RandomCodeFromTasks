#include <stdio.h>
// 4.3 tree
//      *
//     ***
//    *****
//   *******
//  *********
//      *
//     ***
//    *****
//   *******
//  *********
//     ###
//     ###
//     ###
int main()
{
    int n = 5, et = 2;

    scanf("%d%d", &et, &n);
    // cantitatea de et
    for (int i = 0; i < et; i++)
    {
        // cate randuri
        for (int k = 1; k <= n; k++)
        {
            // spatiu
            for (int j = 0; j < n - k; j++)
            {
                printf(" ");
            }
            // stelele
            for (int j = 1; j <= 2 * k - 1; j++)
            {
                printf("*");
            }
            printf("\n");
        }
    }
    // trunchiu
    for (int j = 0; j < 3; j++)
    {

        for (int i = 0; i < n - 2; i++)
        {
            printf(" ");
        }
        printf("###\n");
    }

    return 0;
}