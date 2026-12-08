#include <iostream>
#include <cmath>
using namespace std;
main()
{

    int n = 1024, x, k = 1;
    // cin >> n;
    float radacina;
    for (int i = 2; i <= n; i++)
    {
        radacina = pow(n, 1.0 / i);
        x = round(radacina);
        if (pow(x, i) == n)
        {

            k = i;
            break;
        }
    }
    if (k == 1)
    {
        x = n;
    }
    cout << x << " puterea: " << k << " = " << n;
    return 0;
}