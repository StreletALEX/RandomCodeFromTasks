#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Char to num
int tovalue(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    else if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    else if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    else
        return -1;
}

// from base p to decimal
int base10(char number[], int base)
{
    int length = strlen(number);
    int decimalValue = 0;
    int power = 1;

    // Process digits from right to left
    for (int i = length - 1; i >= 0; i--)
    {
        int digit = tovalue(number[i]);

        if (digit < 0 || digit >= base)
        {
            printf("ERROR\n");
            return -1;
        }

        decimalValue += digit * power;
        power *= base;
    }

    return decimalValue;
}

int main()
{
    char number[50];
    int base;

    printf("Enter base: ");
    scanf("%d", &base);

    if (base < 2 || base > 36)
    {
        printf("ERROR\n");
        return 1;
    }

    printf("Enter number in base %d: ", base);
    scanf("%49s", number); // safer input

    int result = base10(number, base);

    if (result != -1)
        printf("Decimal value: %d\n", result);

    return 0;
}