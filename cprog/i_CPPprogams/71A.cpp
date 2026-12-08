#include <iostream>
#include <string>
using namespace std;

int main()
{
    int l, n;
    cin >> n;
    string world;

    for (int i = 0; i < n; i++)
    {

        cin >> world;
        l = world.length();
        if (l > 10)
        {
            cout << world[0] << l - 2 << world[l - 1] << endl;
        }
        else
            cout << world << endl;
    }
    return 0;
}