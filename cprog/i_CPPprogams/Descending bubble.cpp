#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include <algorithm>

using namespace std;
using namespace std::chrono;

void bubbleSort(vector<int> &arr)
{
    int n = arr.size();
    bool swapped;

    for (int i = 0; i < n - 1; i++)
    {
        swapped = false;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

int chooseSize()
{
    int choice;
    cout << "Choose number of elements:\n";
    cout << "1 - 100\n";
    cout << "2 - 1 000\n";
    cout << "3 - 10 000\n";
    cout << "4 - 100 000\n";
    cout << "5 - 1 000 000\n";
    cin >> choice;

    switch (choice)
    {
    case 1:
        return 100;
    case 2:
        return 1000;
    case 3:
        return 10000;
    case 4:
        return 100000;
    case 5:
        return 1000000;
    default:
        return -1;
    }
}

int main()
{
    int n = chooseSize();
    if (n == -1)
    {
        cout << "Invalid choice.\n";
        return 0;
    }

    vector<int> arr(n);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(-1000000, 1000000);

    // First half sorted
    for (int i = 0; i < n / 2; i++)
        arr[i] = i + 1;

    // Second half random
    for (int i = n / 2; i < n; i++)
        arr[i] = dist(gen);

    cout << "\nHalf sorted, half random array (" << n << " elements)\n";

    auto start = high_resolution_clock::now();
    bubbleSort(arr);
    auto stop = high_resolution_clock::now();

    duration<double> elapsed = stop - start;

    cout << fixed << setprecision(6);
    cout << "Time taken: " << elapsed.count() << " seconds\n";

    return 0;
}