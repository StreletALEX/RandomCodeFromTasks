#include <stdio.h>
#include <math.h>
typedef unsigned long long ull;
int Triangular(ull x) // check if number is triangular
{
    ull trianum = 8 * x + 1;
    ull restul = (ull)sqrt(trianum);
    return (restul * restul == trianum);
}
int main()
{
    ull n;
    printf("Enter n: ");
    scanf("%llu", &n);

    ull combinatii = 0;

    for (ull i = 0; i * (i + 1) / 2 <= n; i++)
    {
        ull first = i * (i + 1) / 2; // get triangular number by index

        for (ull j = i; first + j * (j + 1) / 2 <= n; j++) // start from i to avoid permutations
        {
            ull second = j * (j + 1) / 2;
            ull third = n - first - second;

            if (third < second) // avoid when second is bigger than second to be "sorted"
            {
                continue;
            }

            if (Triangular(third)) // add permutation to total combination
            {
                if (first == second && second == third)
                {
                    combinatii += 1;
                }
                else if (first == second || second == third || first == third)
                {
                    combinatii += 3;
                }
                else
                {
                    combinatii += 6;
                }
            }
        }
    }

    printf("G(%llu) = %llu\n", n, combinatii);

    return 0;
}
