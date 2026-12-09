#include <stdio.h>
#include <string.h>

int main()
{
    typedef struct
    {
        char name[50];
        int a, b, c, sum;
    } tara;

    int n;

    tara tari[100], temp;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%s %d %d %d", tari[i].name, &tari[i].a, &tari[i].b, &tari[i].c);
        tari[i].sum = tari[i].a + tari[i].b + tari[i].c;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (tari[i].sum < tari[j].sum)
            {
                temp = tari[i];
                tari[i] = tari[j];
                tari[j] = temp;
            }
            else if (tari[i].sum == tari[j].sum && strcmp(tari[i].name, tari[j].name) > 0)
            {
                temp = tari[i];
                tari[i] = tari[j];
                tari[j] = temp;
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        printf("%s %d\n", tari[i].name, tari[i].sum);
    }

    return 0;
}