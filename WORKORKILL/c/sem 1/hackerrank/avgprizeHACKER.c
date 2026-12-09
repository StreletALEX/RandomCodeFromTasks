#include <stdio.h>

int main()
{
    int students = 0, sindex = 0;
    double mark = 0, high = -1;
    scanf("%d", &students);
    for (int i = 0; i < students; i++)
    {
        scanf("%lf", &mark);
        if (mark < 2 || mark > 10)
        {
            printf("Error");
            return 0;
        }
        if (high <= mark)
        {
            high = mark;
            sindex = i + 1;
        }
    }

    printf("%d\n%d lei", sindex, (int)(high * 200));

    return 0;
}