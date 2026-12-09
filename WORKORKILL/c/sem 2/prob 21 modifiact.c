#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <math.h>

// Function to find second minimum
int secmin(int a[], int n, int *index)
{
    if (n < 2) // if array has 1 element has not second
    {
        return -1;
    }

    int min1 = a[0], min2 = INT_MAX;
    int i;

    for (i = 1; i < n; i++)
    {
        if (a[i] < min1) // search for minimum and last minumum give to second
        {
            min2 = min1;
            min1 = a[i];
        }
        else if (a[i] > min1 && a[i] < min2) // if is smaller than second and bigger than smaller
        {
            min2 = a[i];
        }
    }

    if (min2 == INT_MAX) // if there are not minimum element
    {
        return -1;
    }

    for (i = 0; i < n; i++) // index of second minimum element
        if (a[i] == min2)
        {
            *index = i;
            break;
        }

    return min2;
}

void insertionSort(int a[], int n)
{
    int i, j, key;
    for (i = 1; i < n; i++)
    {
        key = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void merge(int a[], int left, int mid, int right)
{
    int i = left, j = mid + 1, k = 0;
    int temp[right - left + 1];

    while (i <= mid && j <= right)
    {
        if (a[i] <= a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while (i <= mid)
        temp[k++] = a[i++];

    while (j <= right)
        temp[k++] = a[j++];

    for (i = left, k = 0; i <= right; i++, k++)
        a[i] = temp[k];
}

void mergeSort(int a[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;
        mergeSort(a, left, mid);
        mergeSort(a, mid + 1, right);
        merge(a, left, mid, right);
    }
}

// printarea arrayului
void printArray(int a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
}

// find primes numbers
void printPrimes(int value)
{
    int positiveValue = (value < 0) ? -value : value;

    printf("Prime numbers smaller than %d:\n", positiveValue);

    if (positiveValue < 2)
    {
        printf("None\n");
        return;
    }

    for (int j = 2; j < positiveValue; j++)
    {
        int isPrime = 1;

        for (int i = 2; i <= sqrt(j); i++)
        {
            if (j % i == 0)
            {
                isPrime = 0;
                break;
            }
        }

        if (isPrime)
        {
            printf("%d ", j);
        }
    }

    printf("\n");
}

int main()
{
    int n;
    int index, value;

    scanf("%d", &n);

    int *a = (int *)malloc(n * sizeof(int)); // alocarea memorii

    if (a == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        a[i] = rand() % 200 - 100;
    }
    value = secmin(a, n, &index);
    printf("Generated array:\n");
    printArray(a, n);

    if (value == -1)
    {
        printf("Second minimum does not exist.\n");
        return 0;
    }

    printf("Second minimum = %d at index %d\n", value, index);

    if (value % 2 != 0) // if number is odd
    {
        printf("Num is odd. Insertion Sort Ascending\n");
        insertionSort(a, n);
    }
    else
    {
        printf("Num is Even. Merge Sort Asceding\n");
        mergeSort(a, 0, n - 1);
    }

    printArray(a, n);
    printPrimes(value);
    free(a);
    return 0;
}
