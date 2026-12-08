#include <iostream>
#include <string>
#include <algorithm>
#include <cstring>
using namespace std;

int main()
{
    int n;
    cin >> n;

    string produs[n], temprod;

    int pret[n][n], cant_preturi[n] = {0}, categorii = 0, idprod = -1, p = 0, nr_min;
    memset(pret, 0, sizeof(pret));
    for (int i = 0; i < n; i++)
    {

        // introducerea datelor
        cin >> temprod >> p;
        idprod = -1;
        for (int j = 0; j < categorii; j++) // creearea indexului
        {
            if (produs[j] == temprod) // vedem daca exista categoria
            {
                idprod = j;
                break;
            }
        }
        if (idprod == -1)
        {
            idprod = categorii;
            produs[categorii] = temprod; // daca nu-i categoria o creem
            categorii++;
        }
        pret[idprod][cant_preturi[idprod]] = p; // adaugarea preturilor
        cant_preturi[idprod]++;
    }

    for (int i = 0; i < categorii; i++) // sortarea pret
    {
        sort(pret[i], pret[i] + n, greater<int>());
    }
    for (int i = 0; i < n - 1; i++) // sortarea index
    {
        nr_min = i;
        for (int j = i; j < categorii; j++)
        {
            if (produs[j] < produs[nr_min])
            {
                nr_min = j;
            }
        }

        swap(produs[i], produs[nr_min]);
        swap(cant_preturi[i], cant_preturi[nr_min]);

        for (int j = 0; j < max(cant_preturi[i], cant_preturi[nr_min]); j++)
        {
            swap(pret[i][j], pret[nr_min][j]);
        }
    }

    for (int i = 0; i < categorii; i++) // afisarea
    {
        cout << produs[i] << " ";
        for (int j = 0; j < cant_preturi[i]; j++)
        {
            cout << pret[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}