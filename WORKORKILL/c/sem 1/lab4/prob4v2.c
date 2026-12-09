#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x - y);
}
int main()
{
    int n, m;
    scanf("%d", &n);
    int arr[n];
    int seconds = 0;

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &m);

        arr[i] = m;
    }

    qsort(arr, n, sizeof(int), compare);

    for (int i = 0; i < n; i++)
    {
        if (arr[i] != 0 && (i == 0 || arr[i] != arr[i - 1]))
        {
            seconds++;
        }
    }

    printf("%d\n", seconds);
    return 0;
}