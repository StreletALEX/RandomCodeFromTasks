#include <iostream>

using namespace std;

int main()
{
    int i, j, n, min, arr[10];

    for (i = 0; i < 10; i++)
    {
        arr[i] = rand();
    }
    n = sizeof(arr) / sizeof(arr[0]);

    for (i = 0; i < n - 1; i++)
    {   // Cel mai mic numar il e pe primul element
        min = i;
        // E pe al doilea element si il compara
        for (j = i + 1; j < n; j++)
        {
        // daca e mai mic, atunci min se face al doilea element
            if (arr[j] < arr[min])
                min = j;
        }
        // Se schimba elementele
        if (min != i)
            swap(arr[min], arr[i]);
    }

    for (i = 0; i < 10; i++)
    {
        cout << arr[i] << " ";
    }

    return 0;
}