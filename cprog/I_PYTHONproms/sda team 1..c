#include <stdio.h>

int main()
{
    numere = 10000;
    int d[numere] = {0};
    int s = 0;

    // calculate de s for each number
    for (int i = 1; i < numere; i++)
    {
        for (int j = i * 2; j < numere; j += i)
        {
            d[j] += i;
        }
    }

    // if there are amicable numbers
    for (int i = 2; i < numere; i++)
    {
        int a = d[i];
        if (a < numere && a != i && d[a] == i)
        {
            s += i;
        }
    }

    printf("%d", s);
    return 0;
}
// v 2
// #include <stdio.h>

//     int sumDiv(int n)
// {
//     if (n == 1)
//         return 0;

//     int s = 1;
//     for (int i = 2; i * i <= n; i++)
//     {
//         if (n % i == 0)
//         {
//             s += i;
//             if (i != n / i)
//                 s += n / i;
//         }
//     }
//     return s;
// }

// int main(void)
// {
//     int s = 0;

//     for (int i = 2; i < 10000; i++)
//     {
//         int a = sumDiv(i);
//         int b = sumDiv(a);

//         if (a != i && b == i)
//         {
//             s += i;
//         }
//     }

//     printf("No-array version s = %d\n", s);
//     return 0;
// }
