#include <stdio.h>
#include <stdlib.h>
// // Smartwatches have an alarm function, which is quite useful, right? Your task is to develop a module for the alarm program,
// specifically to calculate the time at which the alarm will ring after XH hours and XM minutes from the set time H and minute M.
// The user wants to set the alarm to ring after XH hours and XM minutes from the current moment.
//  The final result should show the time at which the alarm will ring, also represented in hours (FH) and minutes (FM).

// // For example, if the current time (H) is 7 and the minute (M) is 15, and we want the alarm to ring in 2 hours (XH) and 8 minutes (XM),
// then the final hour (FH) will be 09 and the final minute (FM) will be 23.
//  The final hour and minute displayed will always consist of 2 digits (see examples below).
int main()
{

    int h = 0, m = 0, M = 0, H = 0; // problem input
    scanf("%d %d %d %d", &H, &M, &h, &m);

    int totalH = H + h + (M + m) / 60;
    int totalM = (M + m);

    printf("%02d %02d", totalH % 24, totalM % 60);
    return 0;
}
