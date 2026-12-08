#include <iostream>

using namespace std;

int main()
{
    int i, f, l, n, x, z,temp[1000], s = 0, min, j;
    cin >> n;
    for (i = 0; i < n; i++)
    {
        cin >> x;
        f = x;
        z = 0;
        l = 0;
        while (x > 0)
        {
            z = x % 10;
            x /= 10;
            l += z;
        }

        l -= z;

        if (l == z)
        {
            temp[s] = f;
            s++;
        }
        

    }
    int arr[s];

    for (int j = 0; j <= s; j++)
    {
       arr[j] = temp[j];
    }
    for (i = 0; i < s - 1; i++)
    {   // Cel mai mic numar il e pe primul element
        min = i;
        // E pe al doilea element si il compara
        for (j = i + 1; j < s; j++)
        {
        // daca e mai mic, atunci min se face al doilea element
            if (arr[j] > arr[min])
                min = j;
        }
        // Se schimba elementele
        if (min != i)
            swap(arr[min], arr[i]);
    }
    


    for (i = 0; i < s; i++)
    {
        cout << arr[i] << " ";
    }

     return 0;
}