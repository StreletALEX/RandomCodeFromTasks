#include <stdio.h>
#include <string.h>
int main()
{
    char str[100];
    int sum = 0;
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
    printf("ASCII values of characters:\n");
    for (int i = 0; str[i] != '\0'; i++)
    {
        int asciiValue = (int)str[i]; // transform to int each index
        printf("%c => %d\n", str[i], asciiValue);
        sum += asciiValue; // sum
    }
    printf("Sum of ASCII values: %d\n", sum);
    return 0;
}