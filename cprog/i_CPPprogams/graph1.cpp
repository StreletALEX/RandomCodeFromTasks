#include <iostream>

using namespace std;

int curent;
int n, d = 0;
int g[100][100] = {0};
bool visitat[100] = {0};
void dfs(int curent)
{
    cout << curent  << " ";
    visitat[curent] = true;
    for (int i = 1; i <= n; i++)
    {
        if (g[curent][i] != 0 && !visitat[i])
        {
            dfs(i);
        }
    }
}
int main()
{
    int i, col, row, nod;
    cin >> nod;
    cin >> n;    /// nr de varfuri
    cin >> curent; // nodul de start

    for (i = 0; i < n; i++)
    {
        cin >> row;
        cin >> col; /// introducerea varfurilor
        cin >> d;   // lungimea varfurilor
        g[row][col] = d;
    }
    dfs(curent);
    int sum = 0;
    for (int i = 1; i <= n; i++) // controleaza daca a fost vizitate toate nodurile
    {
        sum += visitat[i];
    }
    if (sum != nod)
    {
        cout << "-1";
    }

    return 0;
}