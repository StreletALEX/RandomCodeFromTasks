#include <stdio.h>
// // Doctor Wunder is close to a new discovery but is encountering some difficulties in developing an optical product.
//  He has a device that captures RGB colors in integer format. The valid value range for a color is 0 – 255. Any other value
//   outside this range will be rounded to the nearest valid value.

// // The problem he is facing is converting RGB values from decimal format to hexadecimal.
// The program receives three integer values as input, and the output should generate a string representing the hexadecimal color,
//  which will always be 6 characters long. See some examples below.
int main()
{
    short x = 0, y = 0, z = 0;
    scanf("%hd %hd %hd", &x, &y, &z);

    // x output
    if (x >= 255) /// FF
    {
        printf("FF");
    }
    else if (x >= 16 && x < 255) // 10 => FF
    {
        printf("%X", x);
    }
    else if (x < 16 && x > 0) //"0" + 0 => F
    {
        printf("0%X", x);
    }
    else // 00
        printf("00");

    // y output
    if (y >= 255) /// FF
    {
        printf("FF");
    }
    else if (y >= 16 && y < 255) // 10 => FF
    {
        printf("%X", y);
    }
    else if (y < 16 && y > 0) //"0" + 0 => F
    {
        printf("0%X", y);
    }
    else // 00
        printf("00");

    // z output
    if (z >= 255) /// FF
    {
        printf("FF");
    }
    else if (z >= 16 && z < 255) // 10 => FF
    {
        printf("%X", z);
    }
    else if (z < 16 && z > 0) //"0" + 0 => F
    {
        printf("0%X", z);
    }
    else // 00
        printf("00");

    return 0;
}