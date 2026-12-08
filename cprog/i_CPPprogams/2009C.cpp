#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    int x = 0, y = 0, k = 0;
    int t;
    cin >> t;

    for (int i = 0; i < t; i++)
    {
        cin >> x >> y >> k;

        cout << max(((x + k - 1) / k) * 2 - 1, 2 * ((y + k - 1) / k)) << endl;
    }
    return 0;
}
