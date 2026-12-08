#include <stdio.h>

int main()
{
    long long N, D;

    scanf("%lld %lld", &N, &D);

    // extragerea intregului din fractie
    if (N >= D)
    {
        printf("%lld", N / D);
        N = N % D; // pastrarea restului impartirii
        if (N != 0)
        {
            printf(",");
        }
    }

    while (N != 0)
    {
        long long x = (D + N - 1) / N;
        printf("1/%lld", x);
        // N           1         N*x - D * 1
        //-    --     -     =   -----------
        // D           x             D*x
        N = N * x - D;
        //--------------
        D = D * x;

        if (N != 0)
        {
            printf(",");
        }
    }

    return 0;
}