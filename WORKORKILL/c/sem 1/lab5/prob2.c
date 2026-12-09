#include <stdio.h>
// 9.2 Hotel
// The roof of the “National” hotel in Chișinău has been damaged and needs repair. A drone was used to film a “map” of the roof, which can be represented as a two-dimensional matrix composed of zeros and ones. Below is an example of the map:

// 0 1 1 0 1 1
// 1 1 1 1 1 0
// 0 0 0 0 0 1
// 0 0 0 0 1 1
// 1 1 0 0 1 1

// Zeros indicate the areas where the roof is damaged,
//  and ones mark areas where the roof is intact.
//  Special tiles are required to repair the roof,
//  which can be placed either horizontally or vertically,
//  and their size can be adjusted as needed.
//  (Only one position—horizontal or vertical—can be used for construction.)

// The repaired zones are displayed with the number 2.
// Visualizing on the map above:
int main()
{
    int a, b, H = 0, V = 0;
    scanf("%d %d", &a, &b);
    int arr[a][b], ok = 1;

    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            scanf("%d", &arr[i][j]);

            if (arr[i][j] == 0)
            {
                printf("2 ");
                ok = 0;
            }

            else if (arr[i][j] == 1)
            {
                printf("1 ");
            }
        }
        printf("\n");
    }
    if (ok)
    {
        printf("OK");
        return 0;
    }

    // pentru Horizontal
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        { // daca e 0 primul element sau precendentul la curent e 1
            if (arr[i][j] == 0 && (j == 0 || arr[i][j - 1] == 1))
                H++;
        }
    }

    // Vertical
    for (int j = 0; j < b; j++)
    {
        for (int i = 0; i < a; i++)
        {
            if (arr[i][j] == 0 && (i == 0 || arr[i - 1][j] == 1))
                V++;
        }
    }

    if (H <= V)
    {
        printf("H%d", H);
    }
    else
        printf("V%d", V);

    return 0;
}