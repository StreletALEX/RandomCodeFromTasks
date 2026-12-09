#include <stdio.h>
#include <limits.h>
// 5.3 Factories
/*A program must count how many batches from factory x were produced cheaper than the minimum price of all competitors.

Input:

n – total number of batches

x – factory code to analyze

Next n lines: c p – factory code and batch price

Output:
The number of batches from factory x with prices lower than the minimum price of any other factory.
If none meet the condition → output 0.*/

int main()
{
    int n, x;
    scanf("%d", &n);
    scanf("%d", &x);

    int c, p, limita = 0, r = 0, min = INT_MAX;
    int pret[10000];

    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &c, &p);
        if (c == x)
        {
            pret[limita++] = p;
        }
        else
        {
            if (p < min)
                min = p;
        }
    }

    // nr de fabrici cu spreturile mai mici ca minimum
    for (int i = 0; i < limita; i++)
    {
        if (pret[i] < min)
            r++;
    }

    printf("%d\n", r);
    return 0;
}
