#include <stdio.h>
// 9.3 Count Islands
// Create a program that will count how many islands are on the map. Islands are marked with 0,
//  while water is marked with 1. Cells of an island can only connect to each other in the directions North,
//  South, West, and East (they do not connect diagonally).
int n, m;
int arr[100][100];

// stanga, dreapta, sus, jos
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, 1, -1};

void dfs(int x, int y)
{
    arr[x][y] = 1;

    for (int k = 0; k < 4; k++)
    {
        int tempx = x + dx[k];
        int tempy = y + dy[k];

        if (tempx >= 0 && tempx < n && tempy >= 0 && tempy < m && arr[tempx][tempy] == 0)
        {
            dfs(tempx, tempy);
        }
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    int islands = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (arr[i][j] == 0)
            {
                islands++;
                dfs(i, j);
            }
        }
    }

    printf("%d", islands);
    return 0;
}
