#include <stdio.h>
#include <ctype.h>

int main()
{
    char ch;

    scanf("%c", &ch);

    if (isupper(ch))
    {
        printf("LETTER\n");
    }
    else if (islower(ch))
    {
        printf("letter\n");
    }
    else if (isdigit(ch))
    {
        printf("digit\n");
    }
    else
    {
        printf("symbol\n");
    }

    return 0;
}