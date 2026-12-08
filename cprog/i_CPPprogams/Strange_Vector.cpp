#include <iostream>
using namespace std;
int main()
{
    int n, paritatea = 0, tempx = 0, tempy = 0, temp = 1;

    cin >> n;
    int arr[n][n];

    for (int i = 0; i < n; i++) /// cin array
    {
        for (int j = 0; j < n; j++)
        {
            cin >> arr[i][j];
        }
    }

    for (int i = 0; i < n; i++) // spre diagonala principala
    {

        if (paritatea % 2 == 0) // sa mearga in jos cout
        {
            tempx = i;
            tempy = 0; // temp ca sa nu ating ciclul principal

            while (tempx >= 0)
            {
                cout << arr[tempx][tempy] << " "; // x-1 y+1, face sa mearge pe diagonalas
                tempx--;
                tempy++;
            }
        }

        if (paritatea % 2 != 0) // sa mearga in sus cout
        {
            tempx = 0;
            tempy = i; // tot ca sus

            while (tempy >= 0)
            {
                cout << arr[tempx][tempy] << " ";
                tempx++;
                tempy--;
            }
        }
        paritatea++;
    }

    for (int i = n - 1; i > 0; i--) // SA FAC CA SA NU SA SE DUCA DUPA LIMITA // de la diagonala principala
    {
        if (paritatea % 2 == 0) // sa mearga in jos cout
        {
            tempx = temp;
            tempy = 0; // temp ca sa nu ating ciclul principal

            while (n - 1 - tempx >= temp)
            {
                cout << arr[tempx][tempy] << " "; // x-1 y+1, face sa mearge pe diagonalas
                tempx--;
                tempy++;
            }
        }

        if (paritatea % 2 != 0) // sa mearga in sus cout
        {
            tempx = 0;
            tempy = temp; // tot ca sus

            while (n - 1 - tempy >= temp)
            {
                cout << arr[tempx][tempy] << " ";
                tempx++;
                tempy--;
            }
        }
        paritatea++;
        temp++;
    }

    return 0;
}
