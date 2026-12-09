#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000
// I am studying at TUM
void swap_chars(char *str)
{
    int len = strlen(str);

    for (int i = 0; i < len - 3; i += 6) // skip blocks
    {
        for (int j = 0; j < 3; j++) // swap blocks
        {
            if (i + j + 3 < len)
            {
                char temp;
                temp = *(str + i + j);
                *(str + i + j) = *(str + i + j + 3);
                *(str + i + j + 3) = temp;
            }
        }
    }
}

int main()
{
    FILE *fin, *fout;
    char str[MAX];

    fin = fopen("input.txt", "w");
    if (fin == NULL)
    {
        printf("Error creating input file.\n");
        return 1;
    }

    fgets(str, MAX, stdin);
    str[strcspn(str, "\n")] = '\0';

    fprintf(fin, "%s", str);
    fclose(fin);
    fin = fopen("input.txt", "r");
    if (fin == NULL)
    {
        printf("Error opening input file.\n");
        return 1;
    }

    fgets(str, MAX, fin);
    fclose(fin);

    fout = fopen("output.txt", "w");
    if (fout == NULL)
    {
        printf("Error creating output file.\n");
        return 1;
    }

    printf("\nInitial string: %s", str);
    fprintf(fout, "Initial string: %s\n", str);

    swap_chars(str);

    printf("\nModified string: %s", str);
    fprintf(fout, "Modified string: %s", str);

    fclose(fout);

    return 0;
}