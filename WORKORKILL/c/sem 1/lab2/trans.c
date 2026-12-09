#include <stdio.h>
// An integer between 20 and 100 (inclusive) is read from the keyboard.
//   Create a program that will transcribe the number into words. For example:

// 20 - twenty
// 42 - forty-two
// 99 - ninety-nine
// 100 - one hundred
// 14 - OUT OF RANGE
// 123 - OUT OF RANGE
int main()
{
    int num;
    scanf("%d", &num);

    if (num < 20 || num > 100)
    {
        printf("OUT OF RANGE\n");
        return 0;
    }

    if (num == 100)
    {
        printf("one hundred\n");
        return 0;
    }

    int a = num / 10; // zecimele
    int b = num % 10; // cifra
    // pentru zecimi
    switch (a)
    {
    case 2:
        printf("twenty");
        break;
    case 3:
        printf("thirty");
        break;
    case 4:
        printf("forty");
        break;
    case 5:
        printf("fifty");
        break;
    case 6:
        printf("sixty");
        break;
    case 7:
        printf("seventy");
        break;
    case 8:
        printf("eighty");
        break;
    case 9:
        printf("ninety");
        break;
    }

    // pentru cifra
    if (b != 0) // sa nu printeze daca e zero
    {
        printf("-");
        switch (b)
        {
        case 1:
            printf("one");
            break;
        case 2:
            printf("two");
            break;
        case 3:
            printf("three");
            break;
        case 4:
            printf("four");
            break;
        case 5:
            printf("five");
            break;
        case 6:
            printf("six");
            break;
        case 7:
            printf("seven");
            break;
        case 8:
            printf("eight");
            break;
        case 9:
            printf("nine");
            break;
        }
    }

    return 0;
}