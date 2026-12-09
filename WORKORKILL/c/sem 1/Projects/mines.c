#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// direcriile
int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1};
int dy[] = {0, 0, 1, -1, -1, 1, 1, -1};

typedef struct Cell_Data
{
    bool is_Mine, Show;
    bool Flaged;
    int Neighbor;
} Cell_Data;

void clear_board(int X_size, int Y_size, Cell_Data table[X_size][Y_size])
{
    for (int i = 0; i < X_size; i++)
    {
        for (int j = 0; j < Y_size; j++)
        {
            table[i][j] = (Cell_Data){false, false, false, 0};
        }
    }
}

int main()
{
    int X_size = 11,
        Y_size = 11,
        mines = 10;

    Cell_Data table[X_size][Y_size];

    srand(time(NULL));

    clear_board(X_size, Y_size, table);

    // place mine in the table if there no other mine in that place
    int placed = 0;
    while (placed < mines)
    {
        int ranX = rand() % X_size;
        int ranY = rand() % Y_size;

        if (table[ranX][ranY].is_Mine == 0)
        {
            table[ranX][ranY].Neighbor = -1;

            if (condition)
            {
                /* code */
            }

            break;
        }
    }

    return 0;
}
