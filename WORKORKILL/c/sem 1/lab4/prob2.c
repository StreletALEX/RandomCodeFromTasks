#include <stdio.h>
// 5.2 Tickets
/*Ana wants a program that filters flight tickets by class and shows their prices in descending order.

Input:

N – number of tickets

C – desired class (uppercase letter)

Next N lines: Pi Ci – ticket price and class

Output:
Prices of tickets with class C, in descending order, separated by spaces.
At least one ticket will match.*/

int main()
{
    int N, i, j, temp, lungimea = 0;
    char bilet;
    int preturile[100000];
    char bt;

    scanf("%d", &N);
    scanf(" %c", &bilet);

    for (i = 0; i < N; i++)
    {
        scanf("%d %c", &temp, &bt);
        if (bt == bilet)
        {
            preturile[lungimea++] = temp;
        }
    }

    // Sort
    for (i = 0; i < lungimea - 1; i++)
    {
        for (j = i + 1; j < lungimea; j++)
        {
            if (preturile[i] < preturile[j])
            {
                temp = preturile[i];
                preturile[i] = preturile[j];
                preturile[j] = temp;
            }
        }
    }

    for (i = 0; i < lungimea; i++)
    {
        printf("%d ", preturile[i]);
    }

    return 0;
}
