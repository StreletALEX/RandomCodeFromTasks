#include <stdio.h>
#include <stdlib.h>

// ---- BUBBLE SORT ----
void bubble_sort(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ---- INSERTION SORT ----
void insertion_sort(int *arr, int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ---- SELECTION SORT ----
void selection_sort(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min_index = i;

        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[min_index])
            {
                min_index = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[min_index];
        arr[min_index] = temp;
    }
}

// ---- PRINT ARRAY ----
void print_array(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main()
{
    int n, choice;

    printf("Enter initial size of array: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));
    if (!arr)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("Enter %d numbers:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    while (1)
    {
        printf("\n==== MENU ====\n");
        printf("1. Bubble Sort\n");
        printf("2. Insertion Sort\n");
        printf("3. Selection Sort\n");
        printf("4. Print Array\n");
        printf("5. Resize Array\n");
        printf("6. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            bubble_sort(arr, n);
            printf("Array sorted with Bubble Sort.\n");
        }
        else if (choice == 2)
        {
            insertion_sort(arr, n);
            printf("Array sorted with Insertion Sort.\n");
        }
        else if (choice == 3)
        {
            selection_sort(arr, n);
            printf("Array sorted with Selection Sort.\n");
        }
        else if (choice == 4)
        {
            printf("Current array: ");
            print_array(arr, n);
        }
        else if (choice == 5)
        {
            int new_n;
            printf("Enter new size: ");
            scanf("%d", &new_n);

            int *temp = realloc(arr, new_n * sizeof(int));
            if (!temp)
            {
                printf("Resize failed, keeping old array.\n");
            }
            else
            {
                arr = temp;
                if (new_n > n)
                {
                    printf("Enter %d more numbers:\n", new_n - n);
                    for (int i = n; i < new_n; i++)
                        scanf("%d", &arr[i]);
                }
                n = new_n;
                printf("Array resized to %d elements.\n", n);
            }
        }
        else if (choice == 6)
        {
            break;
        }
        else
        {
            printf("Invalid choice!\n");
        }
    }

    free(arr);
    return 0;
}