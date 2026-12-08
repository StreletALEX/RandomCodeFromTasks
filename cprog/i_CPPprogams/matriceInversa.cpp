#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    int n, i, m = 1;

    ifstream inna;
    inna.open("input.txt");
    if (!inna.is_open())
    {
        cout << "Nu sa deschis fileul";
    }

    inna >> n;
    int arr[n][n];

    // IN-------
    for (int i = 0; i < n; i++) // fac sirul
    {
        for (int j = 0; j < n; j++)
        {
            inna >> arr[i][j];
        }
    }
    ///--------------

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (i == j)
            {
                break;
            }
            if (i != j)
            {
                swap(arr[i][j], arr[j][i]);
            }
           
        }
        m++;
    } 
    /// OUT-----
    for (int i = 0; i < n; i++) // fac sirul
    {
        for (int j = 0; j < n; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    ///-----
    return 0;
}