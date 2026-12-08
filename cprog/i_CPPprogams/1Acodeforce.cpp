#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double n, m, a, r;

    cout << "Introdu marimele" << endl;
    cin >> n >> m >> a;

    // r = ceil((n * m) / (a * a));

    r = ceil(m / a) * ceil(n / a);

    cout << r;

    return 0;
}
