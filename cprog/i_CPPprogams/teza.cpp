#include <iostream>
#include <string>
using namespace std;

int main()
{   //afla valoare unei expresii de genul 1+3-4+5-4+4+5+5 din string
    string exp;
    int a, n = 0, rs = 0;
    char op = '+';
    cout << "expresie ";
    cin >> exp;

    a = exp.size();
    for (int i = 0; i < a; i++)
    {
        if (exp[i] == '+' || exp[i] == '-')
        {    
            op = exp[i];
        }
        if (isdigit(exp[i]))
        {
            n = n * 10 + (exp[i] - '0');
        }
        if (i + 1 == a || exp[i + 1] == '+' || exp[i + 1] == '-')
        {
            if (op == '+')
            {
                rs += n;
            }
            if (op == '-')
            {
                rs -= n;
            }
            n = 0;
        }
    }
    cout << "rs= " << rs;

    return 0;
}