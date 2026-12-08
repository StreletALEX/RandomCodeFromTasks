#include <iostream>
#include <fstream>

using namespace std;
int main()
{
    int a, b;
    ifstream fin("input.txt");
    ofstream fout("out.txt");

    fin >> a >> b;
    fout << a + b;
    sort(arr, arr + n);
    fin.close();
    fout.close();
    return 0;
} //
