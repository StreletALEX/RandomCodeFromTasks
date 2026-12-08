#include <stdio.h>
#include <string.h>

int possible(char *u, char *s1, char *s2)
{
    char *p1 = strstr(u, s1);
    if (!p1)
    {
        return 0;
    }
    char *p2 = strstr(p1 + strlen(s1), s2);
    return p2 != NULL;
}

int main()
{
    char t[100005], s1[105], s2[105], rev[100005];

    scanf("%s", t);
    scanf("%s", s1);
    scanf("%s", s2);

    int n = strlen(t);

    // Build reversed string
    for (int i = 0; i < n; i++)
    {
        rev[i] = t[n - 1 - i];
    }
    rev[n] = '\0';

    int forward = possible(t, s1, s2);
    int backward = possible(rev, s1, s2);

    if (forward && backward)
    {
        printf("both\n");
    }
    else if (forward)
    {
        printf("forward\n");
    }
    else if (backward)
    {
        printf("backward\n");
    }
    else
    {
        printf("fantasy\n");
    }

    return 0;
}
