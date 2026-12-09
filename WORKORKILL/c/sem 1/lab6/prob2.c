#include <stdio.h>
#include <string.h>

int main()
{
    typedef struct
    {
        char tree[11];
        char color[50][50];
        int nrculori;

    } copaci;

    int n, nrcopaci = 0, CopacExista, Fexista, total = 0;
    char ctemp[11], ftemp[50];
    copaci arr[100];

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%s %s", ctemp, ftemp);

        CopacExista = 1;
        Fexista = 1;

        for (int j = 0; j < nrcopaci; j++)
        { // if tree already exist
            if (strcmp(ctemp, arr[j].tree) == 0)
            {
                CopacExista = 0;
                // if color already exist
                for (int k = 0; k < arr[j].nrculori; k++)
                {
                    if (strcmp(arr[j].color[k], ftemp) == 0)
                    {
                        Fexista = 0;
                        break;
                    }
                }
                // insert the new color
                if (Fexista)
                {
                    strcpy(arr[j].color[arr[j].nrculori++], ftemp);
                    total++;
                }
            }
        }
        // make a new tree
        if (CopacExista)
        {
            strcpy(arr[nrcopaci].tree, ctemp);
            arr[nrcopaci].nrculori = 0;
            strcpy(arr[nrcopaci].color[arr[nrcopaci].nrculori++], ftemp);
            total++;
            nrcopaci++;
        }
    }

    printf("%d", total);

    return 0;
}