#include <stdio.h>
#include <limits.h>
// Create a program that calculates the maximum possible product of two numbers from the given list.
int main()
{
    int n = 0, nums, min1 = INT_MAX, min2 = INT_MAX, max1 = INT_MIN, max2 = INT_MIN;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &nums);

        // 2 min
        if (nums < min1)
        {
            min2 = min1;
            min1 = nums;
        }
        else if (nums < min2)
        {
            min2 = nums;
        }

        // 2 max
        if (nums > max1)
        {
            max2 = max1;
            max1 = nums;
        }
        else if (nums > max2)
        {
            max2 = nums;
        }
    }

    printf("%d", (min1 * min2) > (max1 * max2) ? (min1 * min2) : (max1 * max2));

    return 0;
}