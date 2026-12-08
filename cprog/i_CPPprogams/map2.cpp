#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

int main()
{
    int n, pret;
    string produs;
    map<string, vector<int>, less<string>> categorie;

    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> produs >> pret;
        categorie[produs].push_back(pret);
    }
    for (auto &i : categorie)
    {
        sort(i.second.begin(), i.second.end(), greater<int>());
    }
    for (auto i : categorie)
    {
        cout << i.first << " ";
        for (auto j : i.second)
        {
            cout << j << " ";
        }
        cout << endl;
    }

    return 0;
}