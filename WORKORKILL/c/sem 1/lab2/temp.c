#include <stdio.h>
#include <ctype.h>
// Three values are read from the keyboard. The first value is a real number,
// and the second and third values are characters (c, C, k, K, f, F) representing the temperature scale (Celsius, Kelvin, and Fahrenheit).
// Create a program that converts the real value from the first scale to the second. The minimum existing temperature is -273.15°C;
//  if a temperature lower than this is indicated, the program displays ERROR.
//  If there was given an invalid scale, the program will also output ERROR The result is rounded to 2 decimal places.
int main()
{
    // c, C, k, K, f, F
    double temp;
    char c1, c2;

    scanf("%lf %c %c", &temp, &c1, &c2);
    c1 = tolower(c1);
    c2 = tolower(c2);
    if ((c1 != 'c' && c1 != 'k' && c1 != 'f') || (c2 != 'c' && c2 != 'k' && c2 != 'f'))
    {
        printf("ERROR");
        return 0;
    }

    // pentru celsius
    if (c1 == 'c')
    {
        if (temp < -273.15)
        {
            printf("ERROR");
            return 0;
        }

        else if (c2 == 'k')
        {

            temp += 273.15;
            printf("%.2f", temp);
        }
        else if (c2 == 'f')
        {
            temp = (temp * 1.8) + 32;
            printf("%.2f", temp);
        }
        else
            printf("%.2f", temp);
        return 0;
    }

    // pentru kelvin
    if (c1 == 'k')
    {
        if (temp < 0)
        {
            printf("ERROR");
            return 0;
        }

        else if (c2 == 'c')
        {

            temp -= 273.15;
            printf("%.2f", temp);
        }
        else if (c2 == 'f')
        {
            temp = (temp - 273.15) * 1.8 + 32;
            printf("%.2f", temp);
        }
        else
            printf("%.2f", temp);
        return 0;
    }
    // pentru farehn
    if (c1 == 'f')
    {
        if (temp < -459.670)
        {
            printf("ERROR");
            return 0;
        }

        else if (c2 == 'c')
        {

            temp = (temp - 32) * (5.0 / 9);
            printf("%.2f", temp);

            return 0;
        }
        else if (c2 == 'k')
        {
            temp = (temp - 32) * (5.0 / 9) + 273.15;
            printf("%.2f", temp);
            return 0;
        }
        else
            printf("%.2f", temp);

        return 0;
    }
}