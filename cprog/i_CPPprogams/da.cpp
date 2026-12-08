#include <iostream>

using namespace std;

int main()
{
    int a;
    cin >> a;
    switch (a % 8)
    {
    case 0:
        cout << "Excelent";
        break;
    case -1:
    case 1:
        cout << "Bine";
        break;
    default:
        cout << "Acceptabil";
    }
    return 0;
}