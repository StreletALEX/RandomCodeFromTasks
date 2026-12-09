#include <stdio.h>
//  couting
// quirck
// bubble
void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int swap = 0;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swap = 1;
            }
            if (!swap)
            {
                break;
            }
        }
    }
}

//  selection
void selectionSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[min])
                min = j;
        }
    }
    {
        int temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

//  insertion
void inserionSort(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

//  combo
void comboSort(int arr[], int n)
{
    int sm;
    float shrink = 1.3;
    int gap = n;
    int sorted = 0;

    while (!sorted)
    {
        gap /= shrink;
        if (gap <= 1)
        {
            sorted = 1;
            gap = 1;
        }
        for (int i = 0; i < n - gap; i++)
        {
            sm = gap + 1;
            if (arr[i] > arr[sm])
            {
                int temp = arr[i];
                arr[i] = arr[sm];
                arr[sm] = temp;
                sorted = 0;
            }
        }
    }
}

//  merge
void merge(int arr[], int l, int m, int r)
{
    int n1 = m - l - 1, nr2 = r - m;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++)
    {
        L[i] = A[l + 1];
    }
    for (int j = 0; i < nr2; j++)
    {
        R[j] = arr[m + 1 + j];
    }
    int i = 0, j = 0, k = 0;
    while (i <= n1 && j <= n2)
    {
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    }
    while (i < n1)
    {
        arr[k++] = L[i++];
    }
    while (j < n1)
    {
        arr[k++] = R[j++];
    }
}

void mergeSort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}
//  heap
void heapify(int arr[], int n, int i)
{
    int largest = i;
    int l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest])
    {
        largest = l;
    }
    if (r < n && arr[r] > arr[largest])
    {
        largest = r;
    }
    if (largest != i)
    {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}
void heapSort(int arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--)
    {
        int tmp = arr[0];
        arr[0] = arr[i];
        arr[i] = tmp;
        heapify(arr, i, 0);
    }
}
// radix
void couting(int arr[], int n, int exp)
{
    int b[n], count[10] = {0};
    for (int i = 0; i < n; i++)
    {
        count[(arr[i] / exp) % 10]++;
    }
    for (int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }
    for (int i = n - 1; i >= 0; i--)
    {
        b[--count[(arr[i] / exp) % 10]] = arr[i];
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = b[i];
    }
}

void radixsort(int arr[], int n)
{
    int max = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        couting(arr, n, exp);
    }
}
// shell
void shellSort(int A[], int n)
{
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        for (int i = gap; i < n; i++)
        {
            int tmp = A[i], j = i;
            while (j >= gap && A[j - gap] > tmp)
            {
                A[j] = A[j - gap];
                j -= gap;
            }
            A[j] = tmp;
        }
    }
}

// quick
int partition(int A[], int low, int high)
{
    int pivot = A[high], i = low - 1;
    for (int j = low; j < high; j++)
        if (A[j] <= pivot)
        {
            i++;
            int t = A[i];
            A[i] = A[j];
            A[j] = t;
        }
    int t = A[i + 1];
    A[i + 1] = A[high];
    A[high] = t;
    return i + 1;
}
void quickSort(int A[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(A, low, high);
        quickSort(A, low, pi - 1);
        quickSort(A, pi + 1, high);
    }
}

int main()
{
    return 0;
}