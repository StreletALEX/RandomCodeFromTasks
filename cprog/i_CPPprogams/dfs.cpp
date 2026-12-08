#include <iostream>

using namespace std;

int main()
{
    int n, i, m, elemente = 0;
    cin >> n;
    int arr[100][100] = {0};
    int row, col, d, curent;
    bool vis[n] = {0};
    3 int q[n];

    for (i = 1; i <= n; i++)
    {
        cin >> row >> col >> d; // introducem graful
        arr[row][col] = d;      // facem tabelul grafului
    }

    cin >> curent; // introducem de unde sa incepem dfs
    v[curent] = true;
    q[1] = curent;
    elemente++;
    for (i = 0; i < elemente; i++)
    {
        for (int j = 1; j <= n; j++) // luam elementul si vedem daca are vecini
        {
            if ((arr[curent][j] != 0) && (v[curent] == 0))
            {
                q
            }
        }
    }
    return 0;
}