#include <stdio.h>
#include <stdlib.h>

int main()
{

    int sec = 0, time; // problem input
    scanf("%d", &time);

    printf("%dH %dm %ds", time / 3600, (time % 3600) / 60, time % 60);
    return 0;
}
