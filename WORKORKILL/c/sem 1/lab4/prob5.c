#include <stdio.h>
#include <string.h>
// 5.5 THE DISCOUNT

// Andrei wants to buy a product during Black Friday.
// The store has a special offer:

// You are given a number p (the original price).

// You must remove exactly k digits from this number.

// The order of the remaining digits must stay the same.

// After removing the digits, you get a new number.

// Your goal is to make this new number as small as possible.

// ⚠️ Important:

// The final number must not have leading zeros (for example, 00012 becomes 12).

// You must remove exactly k digits, no more, no less.
int main()
{
    char a[21] = {}, r[21] = {};
    scanf("%s", a);

    int size = 0, k, b = 0;
    scanf("%d", &k);

    for (int i = 0; a[i] != '\0'; i++)
    {
        size = i + 1;
    }

    if (k == size)
    {
        printf("0");
        return 0;
    }

    // pune la r cifrele cele mai mici, 89011 => 11
    for (int i = 0; i < size; i++)
    {
        // schimbam cu locul cifrele cele mai mici
        while (b > 0 && r[b - 1] > a[i] && k > 0)
        {
            b--;
            k--;
        }
        r[b++] = a[i];
    }

    b -= k; // stergem ultimele cifre din numar daca nu sa sters nimic pana amu
    r[b] = '\0';

    // de unde se incepe prima cifra
    int start = 0;
    while (r[start] == '0' && r[start + 1] != '\0')
    {
        start++;
    }
    // sa se afiseze de la pozitia start
    printf("%s\n", r + start);

    return 0;
}