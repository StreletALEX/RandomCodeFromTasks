#include <stdio.h>
#include <time.h>

#define MOD 1000000000LL
#define SIZE 8

int main()
{
    clock_t start = clock();
    // Transition matrix (defines the recurrence)
    long long T[SIZE][SIZE] = {
        {2, 2, -1, -3, -5, 4, -2, 4},
        {1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0}};

    // state[i] = C(current_step - i)
    long long state[SIZE] = {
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

    for (int step = 9; step <= N; step++)
    {

        long long newC = 0;

        // Compute next value using recurrence (first row of matrix)
        for (int i = 0; i < SIZE; i++)
        {
            newC = (newC + T[0][i] * state[i]) % MOD;
        }

        // Fix negative modulo
        if (newC < 0)
            newC += MOD;

        // Shift values right
        for (int i = SIZE - 1; i > 0; i--)
        {
            state[i] = state[i - 1];
        }

        // Put new value in front
        state[0] = newC;
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    // Result is C(N)
    printf("Last 9 digits of C(%d): %09lld\n", N, state[0]);
    printf("Execution time: %.9f seconds\n", time_spent);

    return 0;
}