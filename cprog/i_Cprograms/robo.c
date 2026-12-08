#include <stdio.h>

int main()
{
    int produs = -1;
    float g;
    float arr[5][101] = {0};
    int marimea[5] = {0};
    while (1) // introducerea dateleor
    {
        scanf("%d", &produs);
        if (produs == 0)
        {
            break;
        }
        scanf("%f", &g);

        if (produs < 1 || produs > 4)
        {
            continue;
        }
        if (g < 0)
        {
            continue;
        }

        arr[produs][marimea[produs]++] = g; // plasarea greutatii dupa indexul la produs
    }

    for (int i = 1; i < 5; i++)
    {
        if (arr[i][0] != 0) // linia 0 o sa fie suma pentru componente
        {
            arr[0][0]++; // daca o sa fie 0, atunci nu-s date corecte
            for (int j = 0; j < marimea[i]; j++)
            {
                arr[0][i] += arr[i][j];
            }
        }
    }

    if (arr[0][0] == 0)
    {
        printf("{empty}");
        return 0;
    }

    char litera[5] = {' ', 'M', 'P', 'H', 'E'};
    for (int i = 1; i <= 4; i++) // printarea
    {
        if (arr[i][0] != 0)
        {
            printf("%c ", litera[i]);
            for (int j = 0; j < marimea[i]; j++)
            {
                printf("%.1f ", arr[i][j]);
            }
            printf("%.1f", arr[0][i]);
            printf("\n");
        }
    }
    return 0;
}