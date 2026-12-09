#include <stdio.h>
void convert(unsigned int number, int base)
{
    char result[32];
    int index = 0;
    if (number == 0)
    {
        printf("0");
        return;
    }
    // convert to another base
    while (number > 0)
    {
        int remainder = number % base;
        if (remainder < 10)
            result[index] = remainder + '0';
        else
            result[index] = remainder - 10 + 'A';
        number = number / base;
        index++;
    }
    // reverse the array
    for (int i = index - 1; i >= 0; i--)
    {
        printf("%c", result[i]);
    }
}
int main()
{
    unsigned int number;
    printf("Enter a natural number: ");
    scanf("%u", &number);
    printf("Binary: ");
    convert(number, 2);
    printf("\nOctal: ");
    convert(number, 8);
    printf("\nHexadecimal: ");
    convert(number, 16);
    return 0;
}