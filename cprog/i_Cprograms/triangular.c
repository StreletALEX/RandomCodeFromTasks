#include <stdio.h>
#include <math.h>
typedef unsigned long long ull;
int isTriangular(ull x) // formula ca sa vad daca numarul e triangular
{
    if (x < 0)
    {
        return 0;
    }
    ull trinum = 8 * x + 1;
    ull root = (ull)sqrt(trinum);
    return (root * root == trinum);
}
int GetIndex(ull x)
{
    if (x < 0)
    {
        return 0;
    }
    ull trinum = 8 * x + 1;
    ull root = sqrt(trinum);
    return ((ull)(root - 1) / 2);
}
int NumberOfTrComb(ull nr)
{
    long count = 0;
    // Loop for n1 (the largest)
    int i = 0;
    for (;; i++)
    {
        ull n1 = (ull)(i * (i + 1) / 2);
        if (n1 >= nr / 3)
        {
            {
                break;
            }
        }
    }

    for (;; i++)
    {
        ull n1 = (ull)i * (i + 1) / 2;
        if (n1 > nr)
        {
            break;
        }

        ull rest = nr - n1;
        // Loop for n2
        int index_rest = GetIndex(rest);
        if (index_rest > i)
        {
            index_rest = i;
        }

        for (int j = index_rest;; j--)
        {
            ull n2 = (ull)j * (j + 1) / 2;
            if (n2 < rest / 2)
                break;
            ull n3 = rest - n2;

            // Enforce ordering: n1 >= n2 >= n3
            // This ensures we only count the unique combination once
            if (n3 >= 0 && n3 <= n2)
            {

                if (isTriangular(n3))
                {
                    if (n1 == n2 && n2 == n3)
                        count += 1;
                    else if (n1 == n2 || n2 == n3 || n1 == n3)
                        count += 3;
                    else
                        count += 6;
                    printf("\nCombination: %lld , %lld , %lld, Rest= %lld", n1, n2, n3, rest);
                }
            }
        }
    }

    printf("\nTotal unique combinations: %ld\n", count);
    return count;
}

int main()

{
    ull number = 17526000000000;
    // ull number = 1000000;
    // ull number = 1000;
    NumberOfTrComb(number);

    return 0;
}