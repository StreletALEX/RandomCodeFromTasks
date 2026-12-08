#include <iostream>

using namespace std;

int main()
{
    int i, x, n, impar = 0, par = 0, y, p = 0;

    cout << "introdu datele: ";
    cin >> y;
    n = y;
    for (;;)
    {
        for (i = 0; n > 0; i++)
        {
            if (i % 2 == 0)
            {
                x = n % 10;
                par += x;
            }
            if (i % 2 != 0)
            {
                x = n % 10;
                impar += x;
            }
            n /= 10;
        }
        if (par == impar)
        {
            break;
        }
        if (par != impar)
        {
            n = y;
            p++;
            n += p;
            par = 0;
            impar = 0;
        }
    }
    y += p;
    cout << y << " - Nr. echilibrat" << endl;

        return 0;
}