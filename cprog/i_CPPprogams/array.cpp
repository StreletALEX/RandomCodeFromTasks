#include <iostream>
using namespace std;
main()
{
    int i, j, x = 4, y = 6;
    int s[x][y];

    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            s[i][j] = i;
        }
    }

    cout << "\nThe 2-D Array is:\n";
    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            cout << "\t" << s[i][j];
        }
        cout << endl;
    }
}