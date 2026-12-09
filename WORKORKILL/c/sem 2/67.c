#include <stdio.h>

int contains67(long long n)
{
    while (n >= 10)
    {
        if (n % 100 == 67) // check last two digits
            return 1;
        n /= 10;
    }
    return 0;
}

int main()
{
    long long count = 0;

    for (long long i = 1; i <= 1000000000LL; i++)
    {
        if (contains67(i))
            count++;
    }

    printf("Count: %lld\n", count);

    return 0;
}