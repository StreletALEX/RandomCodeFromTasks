#include <stdio.h>
#include <math.h>
// A team of programmers is developing a program for working with networks. Unfortunately, the core library they are using for
// their work broke after the new update. The team urgently needs a program that will receive two IP addresses as input from stdin
// and will display on stdout how many addresses are between these two IPs (including the first, excluding the last). For example,
// there are 4 addresses between IP 192.168.1.1 and 192.168.1.5. The first IP is read from the first line, and the second IP is read
// from the second line. The program should display on stdout the number of addresses between these two IPs (including the first, excluding the last). The input data will always be valid. The maximum valid number in an IP address is 255 (min is 0).
int main()
{
    long long a1, b1, c1, d1;
    long long a2, b2, c2, d2;

    // Read two IPs
    scanf("%lld.%lld.%lld.%lld", &a1, &b1, &c1, &d1);
    scanf("%lld.%lld.%lld.%lld", &a2, &b2, &c2, &d2);
    //                  last            third               second                          first
    //    printf("%lld", (abs(d1 - d2) + (abs(c1 - c2) * 256) + (abs(b1 - b2) * 256 * 256) + (abs(a1 - a2) * 256 * 256 * 256)));
    long long sum;
    sum = (d2 - d1) + (c2 - c1) * 256 + (b2 - b1) * 256 * 256 + (a2 - a1) * 256 * 256 * 256;
    if (sum < 0)
    {
        sum *= -1;
    }

    printf("%lld", sum);
    // printf("%lld", abs((d1 - d2) + (c1 - c2) * 256) + (b1 - b2) * 256 * 256 + (a1 - a2) * 256 * 256 * 256);
    return 0;
}