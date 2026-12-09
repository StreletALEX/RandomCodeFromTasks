#include <stdio.h>
#include <time.h>
#include <stdlib.h>
// 9.4 Tic Tac Toe
//  Castigatorul
int win(int arr[3][3], int who)
{
    if ((arr[0][0] == who && arr[1][0] == who && arr[2][0] == who) || (arr[0][1] == who && arr[1][1] == who && arr[2][1] == who) || (arr[0][2] == who && arr[1][2] == who && arr[2][2] == who))
    {
        return 1; // Vertical
    }
    else if ((arr[0][0] == who && arr[0][1] == who && arr[0][2] == who) || (arr[1][0] == who && arr[1][1] == who && arr[1][2] == who) || (arr[2][0] == who && arr[2][1] == who && arr[2][2] == who))
    {
        return 1; // Orizontal
    }
    else if ((arr[0][0] == who && arr[1][1] == who && arr[2][2] == who) || (arr[0][2] == who && arr[1][1] == who && arr[2][0] == who))
    {

        return 1; // Diagonala
    }

    return 0;
}

// Print array

void board(int arr[3][3])
{
    printf("\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (arr[i][j] == 1)
                printf("\033[47;1;31m X \033[0m"); // White bg + Red X
            else if (arr[i][j] == 2)
                printf("\033[47;1;32m O \033[0m"); // White bg + Green O
            else
                printf("\033[47;30m . \033[0m"); // White bg + Black dot
        }
        printf("\n");
    }
    printf("\n");
}

// Block X move
int block(int arr[3][3], int *xtemp, int *ytemp)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (arr[i][j] == 0)
            {
                arr[i][j] = 1;
                if (win(arr, 1))
                {
                    *xtemp = i;
                    *ytemp = j;
                    arr[i][j] = 0;
                    return 1;
                }
                arr[i][j] = 0;
            }
        }
    }
    return 0;
}

// O win move
int Owin(int arr[3][3], int *xtemp, int *ytemp)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (arr[i][j] == 0)
            {
                arr[i][j] = 2;
                if (win(arr, 2))
                {
                    *xtemp = i;
                    *ytemp = j;
                    arr[i][j] = 0;
                    return 1;
                }
                arr[i][j] = 0;
            }
        }
    }
    return 0;
}

int main()
{
    srand(time(NULL));

    int arr[3][3] = {0};
    int x, y;
    int ranX, ranY;

    board(arr);
    for (int i = 0; i < 5; i++)
    {
        // X move
        while (1)
        {
            scanf("%d%d", &x, &y);
            if ((x < 0 || x > 2) || (y < 0 || y > 2))
            {
                printf("Wrong Move \n");
                continue;
            }

            if (arr[x][y] == 0)
            {
                arr[x][y] = 1;
                break;
            }
            else
            {
                printf("Wrong Move \n");
            }
        }

        // O move
        if (i < 4)
        {
            int xtemp = -1, ytemp = -1;
            if (Owin(arr, &xtemp, &ytemp))
            {
                arr[xtemp][ytemp] = 2;
            }
            else if (block(arr, &xtemp, &ytemp))
            {
                arr[xtemp][ytemp] = 2;
            }
            // for fork cases
            else if (i == 0 && (arr[1][1] == 0))
            {
                arr[1][1] = 2;
            }
            else if (i == 0 && (arr[1][1] == 1))
            {
                arr[2][2] = 2;
            }
            else if (i == 1 && ((arr[0][0] == 1 && arr[2][2] == 1) || (arr[0][2] == 1 && arr[2][0] == 1)))
            {
                arr[2][1] = 2;
            }
            else if (i == 1 && (arr[0][0] == 1 && arr[1][1] == 1) || (arr[2][2] == 1 && arr[1][0] == 1) || (arr[2][0] == 1 && arr[1][2] == 1) || (arr[0][0] == 1 && arr[2][1] == 1))
            {
                arr[2][0] = 2;
            }
            else if (i == 1 && (arr[0][0] == 1 && arr[1][2] == 1))
            {
                arr[0][2] = 2;
            }

            // random if no other move
            else
            {
                while (1)
                {
                    ranX = rand() % 3;
                    ranY = rand() % 3;
                    if (arr[ranX][ranY] == 0)
                    {
                        arr[ranX][ranY] = 2;
                        break;
                    }
                }
            }
        }

        board(arr);
        if (win(arr, 1))
        {
            printf("\n\033[1;31mX\033[0m won!");
            return 0;
        }
        else if (win(arr, 2))
        {
            printf("\n\033[1;32mO\033[0m won!");
            return 0;
        }
    }

    printf("\n\033[1;33mDRAW!\033[0m");
    return 0;
}