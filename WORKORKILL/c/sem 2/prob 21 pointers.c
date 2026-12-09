#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

// Function to find second minimum
void secmin(int *a, int n, int *value, int *index)
{
    if (n < 2)
    {
        *value = -1;
        return;
    }

    int min1 = *a;
    int min2 = INT_MAX;

    for (int i = 1; i < n; i++)
    {
        if (*(a + i) < min1)
        {
            min2 = min1;
            min1 = *(a + i);
        }
        else if (*(a + i) > min1 && *(a + i) < min2)
        {
            min2 = *(a + i);
        }
    }

    if (min2 == INT_MAX)
    {
        *value = -1;
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (*(a + i) == min2)
        {
            *index = i;
            break;
        }
    }

    *value = min2;
}

void insertionSort(int *a, int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = *(a + i);
        int j = i - 1;

        while (j >= 0 && *(a + j) > key)
        {
            *(a + j + 1) = *(a + j);
            j--;
        }
        *(a + j + 1) = key;
    }
}

void shellSort(int *a, int n)
{
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        for (int i = gap; i < n; i++)
        {
            int temp = *(a + i);
            int j;

            for (j = i; j >= gap && *(a + j - gap) < temp; j -= gap)
            {
                *(a + j) = *(a + j - gap);
            }

            *(a + j) = temp;
        }
    }
}

// Print array
void printArray(int *a, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", *(a + i));
    }
    printf("\n");
}

int main()
{
    int n;
    int value, index;

    scanf("%d", &n);

    int *a = (int *)malloc(n * sizeof(int));

    if (a == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < n; i++)
    {
        *(a + i) = rand() % 200 - 100; // fill array
    }
    printf("Generated array:\n");
    printArray(a, n);

    secmin(a, n, &value, &index);

    if (value == -1)
    {
        printf("Second minimum does not exist.\n");
        free(a);
        return 0;
    }

    printf("Second minimum = %d at index %d\n", value, index);

    if (value % 2 != 0)
    {
        printf("Number is odd. Insertion Sort (Ascending)\n");
        insertionSort(a, n);
    }
    else
    {
        printf("Number is even. Shell Sort (Descending)\n");
        shellSort(a, n);
    }

    printf("Sorted array:\n");
    printArray(a, n);

    free(a);
    return 0;
}
