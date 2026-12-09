#include <stdio.h>
// 4.1 Imagine Dragons
//  However, just counting dragons was boring as well, so she entertained herself at best she could.
//  Tonight she imagined that all dragons were here to steal her, and she was fighting them off.
//   Every k-th dragon got punched in the face with a frying pan. Every l-th dragon got his tail shut into the balcony door.
//   Every m-th dragon got his paws trampled with sharp heels. Finally, she threatened every n-th dragon to call her mom, and he withdrew in panic.

// How many imaginary dragons suffered moral or physical damage tonight, if the princess counted a total of d dragons?

int main()
{
    int k, l, m, n, d, batuti = 0;

    scanf("%d %d %d %d %d", &k, &l, &m, &n, &d);

    for (int i = 1; i <= d; i++)
    {
        if (i % k == 0 || i % l == 0 || i % m == 0 || i % n == 0)
        {
            batuti++;
        }
    }
    printf("%d", batuti);
    return 0;
}