#include <stdio.h>

int main()
{
    int n, m, max;
    scanf("%d%d", &n, &m);
    int arr[n], brr[m];
    max = n < m ? m : n;
    int same[max], temp = 0;

    // input 1
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }
    // input 2
    for (int i = 0; i < m; i++)
    {
        scanf("%d", &brr[i]);
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        { // daca elementele sunt egale
            if (brr[j] == arr[i])
            {
                // daca elementele sunt deja in array
                int este = 1;
                for (int k = 0; k < temp; k++)
                {
                    if (same[k] == brr[j])
                    {
                        este = 0;
                        break;
                    }
                }

                if (este)
                {
                    same[temp++] = brr[j];
                }
                break;
            }
        }
    }

    // sortarea
    for (int i = 0; i < temp - 1; i++)
    {
        for (int j = 0; j < temp - 1; j++)
        {
            if (same[j] > same[j + 1])
            {
                max = same[j];
                same[j] = same[j + 1];
                same[j + 1] = max;
            }
        }
    }

    // printarea
    for (int i = 0; i < temp; i++)
    {
        printf("%d ", same[i]);
    }
    return 0;
}
