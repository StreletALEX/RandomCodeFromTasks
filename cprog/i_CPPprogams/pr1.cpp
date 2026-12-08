#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    int n, m = 0, fn = 1, fn_1 = 1, fn_2 = 0, f = 0, a, b;
    ifstream input("input.txt");

    if (!input.is_open())
    {
        cout << "Nu sa deschis fileul";
    }

    cout << "se citeste a: ";
    input >> a;
    cout << "se citeste b: ";
    input >> b;
    input.close();

    for (; a <= b; a++)
    {
        n = a;
        while (n > 0) // cate 1 are numarul in binar
        {
            m += n % 2;
            n /= 2;
        }
        while (m >= fn) // creaza sirul lui finonacci si verifica daca numarul e unul fibonacci
        {
            fn = fn_1 + fn_2;
            fn_2 = fn_1;
            fn_1 = fn;
            if (fn == m)
            {
                f++;
            }
        }
        m = 0;
        fn = 1; // reset
        fn_1 = 1;
        fn_2 = 0;
    }
    cout << f;

    ofstream out("out.txt");

    if (!out.is_open())
    {
        cout << "Nu sa deschis fileul";
    }

    out << f;
    out.close();
    return 0;
}