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
            printf(", ");
    }
    printf("}\n\n");
}

void check(int y, int x, int arr[y][x], int startIndex, int endIndex, int col, int length, int *total, int *maxLength, int *maxStart, int *maxEnd, int *maxCol)
{
    if (length > 1)
    {
        if (length > *maxLength)
        {
            *maxLength = length;
            *maxStart = startIndex;
            *maxEnd = endIndex;
            *maxCol = col;
        }

        output(y, x, arr, startIndex, endIndex, col);
        *total += length;
    }
}

void printMatrix(int y, int x, int arr[y][x])
{
    printf("\n\n");
    for (int i = 0; i < y; i++)
    {
        for (int j = 0; j < x; j++)
            printf("%4d ", arr[i][j]);
        printf("\n");
    }
}

void comboSort(int arr[], int n)
{
    int gap = n;
    int swapped = 1;

    while (gap > 1 || swapped)
    {
        gap = (gap * 10) / 13;
        if (gap < 1)
            gap = 1;

        swapped = 0;

        for (int i = 0; i + gap < n; i++)
        {
            if (arr[i] < arr[i + gap])
            {
                int temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
                swapped = 1;
            }
        }
    }
}

int getMax(int arr[], int n)
{
    int max = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
            max = arr[i];
    }

    return max;
}
void countingSort(int arr[], int n, int exp)
{
    int output[n];
    int count[10] = {0};

    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;

    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--)
    {
        int index = (arr[i] / exp) % 10;
        output[count[index] - 1] = arr[i];
        count[index]--;
    }

    for (int i = 0; i < n; i++)
        arr[i] = output[i];
}

void radix(int arr[], int n)
{
    int max = getMax(arr, n);

    for (int exp = 1; max / exp > 0; exp *= 10)
        countingSort(arr, n, exp);

    for (int i = 0; i < n / 2; i++)
    {
        int temp = arr[i];
        arr[i] = arr[n - 1 - i];
        arr[n - 1 - i] = temp;
    }
}
// recursive aproach

void processRows(int y, int x, int arr[y][x], int col, int row, int length, int startIndex, int *total, int *maxLength, int *maxStart, int *maxEnd, int *maxCol)
{
    if (row >= y - 1)
    {
        if (length > 1)
        {
            check(y, x, arr, startIndex, y - 1, col, length, total, maxLength, maxStart, maxEnd, maxCol);
        }
        return;
    }

    if (arr[row][col] + 1 == arr[row + 1][col])
    {
        if (length == 1)
            startIndex = row;

        processRows(y, x, arr, col, row + 1, length + 1, startIndex, total, maxLength, maxStart, maxEnd, maxCol);
    }
    else
    {
        if (length > 1)
        {
            check(y, x, arr, startIndex, row, col, length, total, maxLength, maxStart, maxEnd, maxCol);
        }

        processRows(y, x, arr, col, row + 1, 1, 0, total, maxLength, maxStart, maxEnd, maxCol);
    }
}

void processColumns(int y, int x, int arr[y][x], int col, int *total, int *maxLength, int *maxStart, int *maxEnd, int *maxCol)
{
    if (col >= x)
        return;

    processRows(y, x, arr, col, 0, 1, 0, total, maxLength, maxStart, maxEnd, maxCol);

    processColumns(y, x, arr, col + 1, total, maxLength, maxStart, maxEnd, maxCol);
}

/* =================================================== */

int main()
{
    int y = a, x = b;
    // int arr[a][b];

    // for (int i = 0; i < y; i++)
    //     for (int j = 0; j < x; j++)
    //         scanf("%d", &arr[i][j]);
    // int y = 5, x = 4;
    // int arr[a][b] = {{11, 1, 21, 3},
    //                  {0, 1, 22, 2},
    //                  {1, 5, 23, 0},
    //                  {2, 5, 4, 7},
    //                  {3, 6, 1, 8}};

    int arr[a][b] = {{0, 1, 21, 3},
                     {1, 1, 22, 2},
                     {2, 5, 23, 0},
                     {3, 5, 4, 7},
                     {4, 6, 1, 8}};
    int total = 0;
    int maxLength = 0;
    int maxStart = 0, maxEnd = 0, maxCol = 0;

    processColumns(y, x, arr, 0, &total, &maxLength, &maxStart, &maxEnd, &maxCol);

    printf("Total number of elements forming subarrays = %d\n", total);

    if (maxLength > 0)
    {
        int temp[maxLength];

        for (int i = 0; i < maxLength; i++)
            temp[i] = arr[maxStart + i][maxCol];

        if (total % 2 == 1)
        {
            printf("Max length is ODD -> Combo Sort\n");
            comboSort(temp, maxLength);
        }
        else
        {
            printf("Max length is EVEN -> Radix Sort\n");
            radix(temp, maxLength);
        }

        for (int i = 0; i < maxLength; i++)
            arr[maxStart + i][maxCol] = temp[i];
    }

    printMatrix(y, x, arr);

    return 0;
}