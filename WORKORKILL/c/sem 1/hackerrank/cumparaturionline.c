#include <stdio.h>
#include <string.h>

int main()
{
    typedef struct
    {
        char categorie[50];
        int pret[1000], cant;
    } produs;

    int n, suma, nrProduse = 0;
    char numele[51];

    produs c[1000], temp;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%s %d", numele, &suma);

        int exista = -1;
        for (int j = 0; j < nrProduse; j++)
        {
            if (strcmp(c[j].categorie, numele) == 0)
            {
                exista = j;
                break;
            }
        }

        if (exista == -1)
        {
            strcpy(c[nrProduse].categorie, numele);
            c[nrProduse].cant = 0;
            exista = nrProduse;
            nrProduse++;
        }

        c[exista].pret[c[exista].cant++] = suma;
    }

    // sortarea categoriilor alfabetic <
    for (int i = 0; i < nrProduse - 1; i++)
    {
        for (int j = i + 1; j < nrProduse; j++)
        {
            if (strcmp(c[i].categorie, c[j].categorie) > 0)
            {
                temp = c[i];
                c[i] = c[j];
                c[j] = temp;
            }
        }
    }

    // sortarea preturilor >
    for (int i = 0; i < nrProduse; i++)
    {
        for (int j = 0; j < c[i].cant - 1; j++)
        {
            for (int k = j + 1; k < c[i].cant; k++)
            {
                if (c[i].pret[j] < c[i].pret[k])
                {
                    suma = c[i].pret[j];
                    c[i].pret[j] = c[i].pret[k];
                    c[i].pret[k] = suma;
                }
            }
        }
    }

    // afisarea
    for (int i = 0; i < nrProduse; i++)
    {
        printf("%s", c[i].categorie);
        for (int j = 0; j < c[i].cant; j++)
        {
            printf(" %d", c[i].pret[j]);
        }
        printf("\n");
    }

    return 0;
}
