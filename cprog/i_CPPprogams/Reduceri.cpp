#include <iostream>

using namespace std;

int main()
{
    int nums, i, x = 0, n, y = 0;
    cout << "introdu : ";
    cin >> nums;

    int temp[nums], after[nums / 2], before[nums / 2];

    for (int i = 0; i < nums; i++)
    {
        cin >> temp[i];
    }

    for (i = 0; i < nums; i++)
    {
        if (temp[i] % 4 != 0)
        {
            after[x] = temp[i];
            x++;
        }
        else if (temp[i] % 4 == 0)
        {
            before[y] = temp[i];
            y++;
        }
    }
    n = sizeof(after) / sizeof(after[0]);
    for (i = 0; i < n; i++)
    {
        cout << after[i] << " ";
    }
    return 0;
}