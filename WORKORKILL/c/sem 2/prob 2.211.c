#include <stdio.h>
#define a 5
#define b 4

void output(int y, int x, int arr[y][x], int startIndex, int endIndex, int col)
{
    printf("C%d subarrs:\n", col + 1);
    printf("a[%d,%d] to a[%d,%d] --> ", startIndex, col, endIndex, col);

    printf("{");

    for (int k = startIndex; k <= endIndex; k++)
    {
        printf("%d", arr[k][col]);

        if (k < endIndex)
        {
            printf(", ");
        }
    }

    printf("}\n\n");
}
void check(int y, int x, int arr[y][x], int startIndex, int endIndex, int col, int length, int *total, int *maxLength, int *maxStart, int *maxEnd, int *maxCol)
{
    if (length > 1)
    {
        // save the longest seq.
        if (length > *maxLength)
        {
            *maxLength = length;
            *maxStart = startIndex;
            *maxEnd = endIndex;
            *maxCol = col;
        }

        output(y, x, arr, startIndex, endIndex, col); // print seq
        *total += length;
    }
}

void countingSort(int arr[], int n)
{
    int count[1001] = {0};

    for (int i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    int index = 0;

    for (int i = 1000; i >= 0; i--)
    {
        while (count[i] > 0)
        {
            arr[index++] = i;
            count[i]--;
        }
    }
}

void heapify(int arr[], int n, int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] < arr[smallest])
    {
        smallest = left;
    }

    if (right < n && arr[right] < arr[smallest])
    {
        smallest = right;
    }

    if (smallest != i)
    {
        int temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;

        heapify(arr, n, smallest);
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
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        heapify(arr, i, 0);
    }
}

void printMatrix(int y, int x, int arr[y][x])
{
    printf("\n\n");
    for (int i = 0; i < y; i++)
    {
        for (int j = 0; j < x; j++)
        {
            printf("%4d ", arr[i][j]);
        }
        printf("\n");
    }
}
int main()
{
    int y = 5, x = 4;
    // int arr[a][b] = {{0, 1, 21, 3},
    //                  {1, 1, 22, 2},
    //                  {2, 5, 23, 0},
    //                  {3, 5, 4, 7},
    //                  {4, 6, 1, 8}};
    int arr[a][b] = {{11, 1, 21, 3},
                     {0, 1, 22, 2},
                     {1, 5, 23, 0},
                     {2, 5, 4, 7},
                     {3, 6, 1, 8}};
    // int y, x;
    // scanf("%d%d", &y, &x);
    // int arr[a][b];
    // for (int i = 0; i < a; i++)
    // {
    //     for (int j = 0; j < b; j++)
    //     {
    //         scanf("%d", &arr[i][j]);
    //     }
    // }

    int total = 0;
    int maxLenght = 0;
    int tempstart, tempend, maxCol = 0;
    for (int j = 0; j < x; j++)
    {
        int length = 1;
        int startIndex = 0, endIndex = 0;

        for (int i = 0; i < y - 1; i++)
        {
            if (arr[i][j] + 1 == arr[i + 1][j])
            {
                if (length == 1)
                {
                    startIndex = i;
                }

                length++;
            }
            else
            {
                if (length > 1)
                {
                    endIndex = i;

                    // Check if is a seq
                    check(y, x, arr, startIndex, endIndex, j, length, &total, &maxLenght, &tempstart, &tempend, &maxCol);
                }

                length = 1;
            }
        }

        // if is on last row
        if (length > 1)
        {
            endIndex = y - 1;

            check(y, x, arr, startIndex, endIndex, j, length, &total, &maxLenght, &tempstart, &tempend, &maxCol);
        }
    }

    printf("Total number of elements forming subarrays = %d\n", total);

    if (maxLenght > 0)
    {
        int temp[maxLenght];

        // Copy sequence into temp array
        for (int i = 0; i < maxLenght; i++)
        {
            temp[i] = arr[tempstart + i][maxCol];
        }

        if (total % 2 == 1)
        {
            printf("Max length is ODD -> Counting Sort\n");
            countingSort(temp, maxLenght);
        }
        else
        {
            printf("Max length is EVEN -> Heap Sort\n");
            heapSort(temp, maxLenght);
        }
        // put data in main array
        for (int i = 0; i < maxLenght; i++)
        {
            arr[tempstart + i][maxCol] = temp[i];
        }
    }

    printMatrix(y, x, arr);
    return 0;
}