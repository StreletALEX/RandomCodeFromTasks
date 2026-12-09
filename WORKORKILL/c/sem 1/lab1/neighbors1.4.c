#include <stdio.h>
// In a village in Moldova, the neighbors are arranged in a specific manner. So when there are 3 pairs of neighbors (n = 3),
// the neighbors are arranged as follows:

// 1| |6

// 3| |4

// 5| |2
int main()
{

    int a, b;
    scanf("%d%d", &a, &b);
    printf("%d", (a * 2 - b) + 1);
    return 0;
}