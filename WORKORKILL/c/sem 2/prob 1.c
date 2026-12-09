#include <stdio.h>
// functie ce calculeaza suma divizorilor penru fiecare numar
void sum(int sums[], int n)
{
    // valorile lui array la 0
    for (int i = 0; i < n; i++)
    {
        sums[i] = 0;
    }
    // adunare divizorilor pana la n
    for (int i = 1; i < n / 2; i++) // modificat n / 2
    {
        for (int j = 2 * i; j < n; j += i)
        {
            sums[j] += i;
        }
    }
}
// calc sumei totale de numere amicable
int sum2(int n)
{
    int sums[n];
    int total = 0;
    sum(sums, n);
    for (int i = 2; i < n; i++)
    {
        int a = sums[i];
        if (a < n && a != i && sums[a] == i)
        {
            total += i;
        }
    }
    return total;
}

// v2
// calcularea sumei divizorilor
int divizorii(int n)
{
    if (n == 1)
    {
        return 0;
    }
    int sum = 1;
    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            sum += i;
            if (i != n / i)
            {
                sum += n / i;
            }
        }
    }
    return sum;
}
// calcularea sumei divizorilor si suma divizorilor la suma recenta
int sum3(int n)
{
    int total = 0;
    for (int i = 2; i < n; i++)
    {
        int a = divizorii(i);
        int b = divizorii(a);
        // suma totala
        if (a != i && b == i)
        {
            total += i;
        }
    }
    return total;
}

int main()
{
    int n = 100000;
    printf("Sum of first version:");
    printf("%d\n", sum2(n)); // v1 pentru viteza
    printf("Sum of second version:");
    printf("%d\n", sum3(n)); // v2 pentru memorie
    return 0;
}