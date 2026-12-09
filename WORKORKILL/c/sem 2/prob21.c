#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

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

void shellSort(int a[], int n)
{
    int gap, i, j, temp;
    for (gap = n / 2; gap > 0; gap /= 2)
    {
        for (i = gap; i < n; i++)
        {
            temp = a[i];
            for (j = i; j >= gap && a[j - gap] < temp; j -= gap)
            {
                a[j] = a[j - gap];
            }
            a[j] = temp;
        }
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
        printf("Num is Even. Shell Sort Descending\n");
        shellSort(a, n);
    }

    printArray(a, n);
    free(a);
    return 0;
}
