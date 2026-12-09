#include <stdio.h>
// The operation of addition is often performed for calculations. Thus, astronomers use the addition operation in their scientific research,
//  but this time they need a special program. Your program must correctly add even extremely large numbers. Create a program that reads two
//  positive non-decimal numbers, from the keyboard and displays their sum on the screen.

// Input Data:
// The first line contains two positive non-decimal numbers separated by a space. The numbers can consist of up to 50 digits.

// Output Data:
// The sum of the two numbers entered from the keyboard.
int main()
{
    char num1[51] = {}, num2[51] = {};
    scanf("%s %s", &num1, &num2);
    int sum[52] = {};
    short size1 = 0, size2 = 0, s1 = 0, s2 = 0; // lenghts vars

    // length for num1
    for (int i = 0; num1[i] != '\0'; i++)
    {
        size1 = i; // lenght of num
    }

    // length for num2
    for (int i = 0; num2[i] != '\0'; i++)
    {
        size2 = i;
    }
    // size1 = sizeof(num1) / sizeof(num1[0]);
    // size2 = sizeof(num2) / sizeof(num2[0]);

    // the biggest size
    int max;
    if (size1 > size2)
    {
        max = size1;
    }
    else
    {
        max = size2;
    }

    // convert char in int
    s1 = num1[size1] - '0';
    s2 = num2[size2] - '0';

    for (int i = 0; i < max + 1; i++) // 51 is max digits from sum
    {
        // if elements from num are ended, set elements to 0
        if (size1 < 0)
        {
            s1 = 0;
        }
        if (size2 < 0)
        {
            s2 = 0;
        }

        sum[i] = s1 + s2; // sum of digits and convert them to int
        size1--;          // from last element to first
        size2--;
        s1 = num1[size1] - '0'; // convert char in int
        s2 = num2[size2] - '0';
    }
    // actual sum, for every elemnt what is >10 subtract 10 and add 1 to the next
    for (int i = 0; i <= max; i++)
    {
        if (sum[i] > 9)
        {
            sum[i] %= 10; // last digit(15 => 5 and add 1 to the next element )
            sum[i + 1]++;
        }
    }
    // if sum is longer than maximum of elements
    if (sum[max + 1] != 0)
    {
        max++;
    }

    // output
    for (int i = max; i >= 0; i--)
    {
        printf("%d", sum[i]);
    }

    return 0;
}