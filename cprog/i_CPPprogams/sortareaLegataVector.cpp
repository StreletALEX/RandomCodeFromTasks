#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstring>
#include <map>
using namespace std;

int main()
{
    int n;
    string produse;
    vector<int> preturi;
    map<string, vector<int>, less<string>> categorie;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int price;
        cin >> produse >> price;
        categorie[produse].push_back(price);
    }
    for (auto &i : categorie)
    {
        sort(i.second.begin(), i.second.end(), greater<int>());
    }
    for (auto pair : categorie)
    {
        cout << pair.first << " ";
        for (auto pret : pair.second)
        {
            cout << pret << " ";
        }
        cout << endl;
    }

    return 0;
}