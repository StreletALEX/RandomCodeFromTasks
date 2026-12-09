#include <stdio.h>
int main()
{
    int n, m;
    char semn;
    scanf("%d %d %c", &n, &m, &semn);
    if (semn != '>' && semn != '<' && semn != '=' && semn != '!')
    {
        printf("ERROR");
        return 0;
    }

    int arr[n + 1];

    for (int i = 0; i <= n; i++)
    {
        arr[i] = 0;
    }

    scanf("%d", &arr[0]);

    int jucator, scor;
    for (int i = 0; i < m; i++)
    {
        scanf("%d %d", &jucator, &scor);
        arr[jucator] += scor;
    }

    if (semn == '>')
    {
        for (int i = 1; i <= n; i++)
        {
            if (arr[i] > arr[0])
            {
                printf("%d(%d) ", i, arr[i]);
            }
        }
    }

    else if (semn == '<')
    {
        for (int i = 1; i <= n; i++)
        {
            if (arr[i] < arr[0])
            {
                printf("%d(%d) ", i, arr[i]);
            }
        }
    }

    else if (semn == '=')
    {
        for (int i = 1; i <= n; i++)
        {
            if (arr[i] == arr[0])
            {
                printf("%d(%d) ", i, arr[i]);
            }
        }
    }
    else if (semn == '!')
    {
        for (int i = 1; i <= n; i++)
        {
            if (arr[i] != arr[0])
            {
                printf("%d(%d) ", i, arr[i]);
            }
        }
    }
    return 0;
}