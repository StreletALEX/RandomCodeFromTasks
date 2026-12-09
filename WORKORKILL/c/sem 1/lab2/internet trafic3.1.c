#include <stdio.h>
// Upon joining an IT company, a contest has been announced. To pass the selection contest,
//  it is necessary to create a program that will help the ACME company to bill its customers in a more differentiated way.
//   The billing logic is as follows:

//     The first 10 GB of traffic used are billed at a rate of 5 lei each (1 – 10 GB 5 lei/GB).
//     The next 10 GB of traffic used are billed at a rate of 3 lei each (11 – 20 GB 3 lei/GB).
//     Any additional GB of traffic used beyond 20 GB are billed at a rate of 1 leu each (≥ 21 GB 1 leu/GB).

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

    if (a > 10) // sum for 20 GB
    {
        sum += 30;
        a -= 10;
    }
    else // sum for <20Gb
    {
        sum += a * 3;
        a = 0;
    }
    sum += a; // sum for >20GB
    printf("%d lei", sum);

    return 0;
}