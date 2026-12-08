#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    int n, d, pasuri = 0;

    ifstream input("input.txt");

    if (!input.is_open())
    {
        cout << "Nu sa deschis fileul";
    }

    cout << "se citeste n... ";
    input >> n; // cate elemente are sirul
    cout << "se citeste d...  ";
    input >> d; // care este valuarea cu care se aduna sirul

    int sir[n];

    for (int i = 0; i < n; i++) // fac sirul
    {
        input >> sir[i];
    }

    for (int i = 0; i < n - 1; i++)
    {
        while (sir[i] >= sir[i + 1]) // daca urmatorul numar din sir e mai mic, atunci in marim
        {
            sir[i + 1] = sir[i + 1] + d;
            pasuri++;
        }
    }
    input.close();
    cout << pasuri;
    ofstream out("out.txt");
    out << pasuri;
    out.close();

    return 0;
}