#include <iostream>

using namespace std;

int main()
{
    int n, cifra, k, temp, rez, temp2, max = -1, usi = 0, x = 1, initial;
    cin >> n;//numarul de usi
    cin >> k;//cheia

    for (int i = 0; i < n; i++)
    {//cifra pe care o lucrez
        cin >> cifra;
        initial  = cifra;
        while (cifra > 9)//daca cifra e posibil numar magic
        {
            temp2 = cifra;
            while (temp2 > 0)// aflu cea mai mare valuare din numar
            {
                temp = temp2 % 10;
                if (temp > max)
                {
                    max = temp;
                }
                temp2 /= 10;
            }
            while (cifra > 0)//reduc cifra cu valoare cea mai mare
            {
                temp = cifra % 10;
                rez = rez + (max - temp) * x;
                x = x * 10;
                cifra /= 10;
            }
            x = 1;                              //curat datele
            max = -1;                           //curat datele
            cifra = rez;                        //schimb cifra initiala cu cea redusa
            rez = 0;                            //curat datele
            if (cifra == initial)               // verific daca sirul poate fi infinit
            {
                break;
            }
            
        }
        if (k == cifra)// daca cifra initiala este posibila pentru cheia data
        {
            usi++;
        }
    }
    cout << endl << usi;

    return 0;
}