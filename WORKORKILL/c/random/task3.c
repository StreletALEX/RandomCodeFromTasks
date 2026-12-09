#include <stdio.h>
#include <string.h>
#include <ctype.h>
// Function to convert a single character to its numeric value
int chartonum(char c)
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
// Function to convert numeric value to a character
char numtochar(int val)
{
    if (val >= 0 && val <= 9)
        return '0' + val;
    else
        return 'A' + (val - 10);
}
// Convert number from base p to decimal
int base10(char number[], int base)
{
    int length = strlen(number);
    int decimalValue = 0;
    int power = 1;
    for (int i = length - 1; i >= 0; i--)
    {
        int digit = chartonum(number[i]);
        if (digit < 0 || digit >= base)
        {
            printf("Invalid digit '%c' for base %d\n", number[i], base);
            return -1;
        }
        decimalValue += digit * power;
        power *= base;
    }
    return decimalValue;
}
// decimal number to base q
void convertFromDecimal(int decimalNumber, int base, char result[])
{
    int index = 0;
    if (decimalNumber == 0)
    {
        result[index++] = '0';
        result[index] = '\0';
        return;
    }
    while (decimalNumber > 0)
    {
        int remainder = decimalNumber % base;
        result[index++] = numtochar(remainder);
        decimalNumber /= base;
    }
    // Reverse
    result[index] = '\0';
    for (int i = 0; i < index / 2; i++)
    {
        char temp = result[i];
        result[i] = result[index - i - 1];
        result[index - i - 1] = temp;
    }
}
int main()
{
    char number[50];
    int baseP, baseQ;
    printf("Enter base p:");
    scanf("%d", &baseP);
    if (baseP < 2 || baseP > 36)
    {
        printf("ERROR\n");
        return 1;
    }
    printf("Enter number in base %d: ", baseP);
    scanf("%s", number);
    int decimalValue = base10(number, baseP);
    if (decimalValue == -1)
        return 1;
    printf("Enter base q: ");
    scanf("%d", &baseQ);
    if (baseQ < 2 || baseQ > 36)
    {
        printf("ERROR\n");
        return 1;
    }
    char result[50];
    convertFromDecimal(decimalValue, baseQ, result);
    printf("Number in base %d: %s\n", baseQ, result);
    return 0;
}