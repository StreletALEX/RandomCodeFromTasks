#include <iostream>
using namespace std;

void f(double x)
{
    cout << x * x * x + x * x << "\n";
    cout << 1 / x + 1 / (x * x);
}

int main()
{
    double x;
    cin >> x;
    f(x);
    return 0;
}