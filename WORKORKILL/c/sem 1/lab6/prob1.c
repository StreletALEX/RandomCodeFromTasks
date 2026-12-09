#include <stdio.h>
#include <string.h>
// 11.1 Anagrams
int main()
{
    int n, indx = 0;
    scanf("%d", &n);

    char arr[n][101], a[101] = {'\0'}, temp;
    for (int i = 0; i < n; i++)
    {
        scanf("%100s", a);
        int size = strlen(a);
        for (int x = 0; x < size; x++)
        {
            for (int y = x + 1; y < size; y++)
            {
                if (a[x] < a[y])
                {
                    temp = a[x];
                    a[x] = a[y];
                    a[y] = temp;
                }
            }
        }
        int exist = 1;
        for (int j = 0; j < indx; j++)
        {
            if (strcmp(a, arr[j]) == 0)
            {
                exist = 0;
                break;
            }
        }

        if (exist)
        {
            strcpy(arr[indx], a);
            indx++;
        }
    }
    printf("%d", indx);

    return 0;
}