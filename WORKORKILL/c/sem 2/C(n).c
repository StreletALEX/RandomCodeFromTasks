#include <stdio.h>
#include <time.h>

int main()
{
    clock_t start = clock();

    int T[8] = {2, 2, -1, -3, -5, 4, -2, 4};
    // C(n)=a1​C(n−1)+a2​C(n−2)+⋯+ak​C(n−k)
    // C(n+1)=2C(n)+2C(n−1)−C(n−2)−3C(n−3)−5C(n−4)+4C(n−5)−2C(n−6)+4C(n−7)

    // save last 8 results
    long long state[8] = {
        243, // C(8)
        105, // C(7)
        46,  // C(6)
        20,  // C(5)
        9,   // C(4)
        4,   // C(3)
        2,   // C(2)
        1    // C(1)
    };
    // input
    int N = 100000;

    // calculate number
    for (int step = 9; step <= N; step++)
    {

        long long newC = 0;

        // use formula for next value
        for (int i = 0; i < 8; i++)
        {
            newC = (newC + T[i] * state[i]) % 1000000000;
        }

        // use module for negative number
        if (newC < 0)
            newC += 1000000000;

        // change values
        for (int i = 8 - 1; i > 0; i--)
        {
            state[i] = state[i - 1];
        }

        // Put new value in front
        state[0] = newC;
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Last 9 digits of C(%d): %09lld\n", N, state[0]);
    printf("Execution time: %.9f seconds\n", time_spent);

    return 0;
}