#include <stdio.h>
#include <string.h>
// 11.4 Logical Expression Evaluator
// 3
// 1&&0||1
// 0||1||0
// !0&&1&&!1

// 1 (2)
// 1 (2)
// 0 (4)
void new_arr(char arr[])
{
    int j = 0;

    for (int i = 0; arr[i] != '\0'; i++)
    {
        if (arr[i] != ' ')
        {
            arr[j++] = arr[i];
        }
    }

    arr[j] = '\0';
}

void NOT(char arr[], int *steps)
{
    int size = strlen(arr);
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == '!')
        {
            arr[i] = ' ';
            arr[i + 1] = !(arr[i + 1] - '0') + '0';
            (*steps)++;
            i++;
        }
    }
    new_arr(arr);
}

void AND(char arr[], int *steps)
{
    int size = strlen(arr);
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == '&')
        {
            arr[i + 2] = ((arr[i - 1] - '0') && (arr[i + 2] - '0')) + '0';
            arr[i - 1] = ' ';
            arr[i] = arr[i + 1] = ' ';

            (*steps)++;
        }
    }
    new_arr(arr);
}

void OR(char arr[], int *steps)
{
    int size = strlen(arr);
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == '|')
        {
            arr[i + 2] = ((arr[i - 1] - '0') || (arr[i + 2] - '0')) + '0';
            arr[i - 1] = ' ';
            arr[i] = arr[i + 1] = ' ';

            (*steps)++;
        }
    }
    new_arr(arr);
}

int main()
{
    int n, steps = 0;
    scanf("%d", &n);

    char arr[100];

    for (int i = 0; i < n; i++)
    {
        scanf("%s", arr);

        NOT(arr, &steps);
        AND(arr, &steps);
        OR(arr, &steps);

        printf("%s (%d)\n", arr, steps);
        steps = 0;
    }

    return 0;
}