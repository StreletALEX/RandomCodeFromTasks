#include <iostream>
using namespace std;
int main()
{
    int i, j = 0, n, x = 0, y = 0;

    cin >> n;
    int arr[n][n];

    for (i = 0; i < n; i++) /// cin array
    {
        for (j = 0; j < n; j++)
        {
            cin >> arr[i][j];
        }
    }
 // vine de la elementul (0,0) pana la (n,n)

    for (int i = 0; i < n * 2 - 1; i++) // dela 0 pana la n - 1 este inainte de diagonala principala
    {                                   // dupa diag principala e de la n pana la n * 2 - 1 (ca si cum de la 0 pana la n, dar fara diag principala (-1))
        if (i % 2 == 0) // din jos in sus ^
        {
            if (i < n)// inainte de diag princ
            {
                x = i;
                y = 0;
            }
            if (i >= n)// dupa de diag princ
            {
                x = n - 1;
                y = i - (n - 1);//  de la 1, 2 ,3 ... n
            }
            while (x >= 0 && y < n)// sa mearga din jos in sus
            {
                cout << arr[x][y] << " ";
                x--;
                y++;
            }
        }
        if (i % 2 != 0) // din sus in jos \/
        {
            if (i < n)// inainte de diag princ          
            {
                y = i;
                x = 0;
            }
            if (i >= n)// dupa de diag princ
            {
                y = n - 1;
                x = i - (n - 1);//  de la 1, 2 ,3 ... n
            }
            while (y >= 0 && x < n)// sa mearga din jos in sus
            {
                cout << arr[x][y] << " ";
                y--;
                x++;
            }
        }
    }

    return 0;
}
