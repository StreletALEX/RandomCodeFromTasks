#include <iostream>

using namespace std;

int main()
{
    int n, i, m;
    cin >> n;
    int arr[n], nr_min = INT_MAX;

    for (i = 0; i < n - 1; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (arr[j] < nr_min)
            {
                nr_min = j;
            }
        }
        swap(arr[i], arr[nr_min]);
    }

    return 0;
}