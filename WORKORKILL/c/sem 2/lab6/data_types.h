#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <stdio.h>
#include <string.h>

/* Date structure for inspection dates */
typedef struct
{
    int day, month, year;
} Date;

/* Equipment structure - custom data type from Lab 5 */
typedef struct
{
    char regNumber[20];
    char type[20];
    char brand[20];
    char color[20];
    Date lastInspection;
    int ownerType;
    char ownerInfo[50];
} Equipment;

/* Function to input Equipment data from user */
Equipment inputEquipment(void)
{
    Equipment eq;

    printf("Registration Number: ");
    scanf("%s", eq.regNumber);

    printf("Type (car/truck/bus): ");
    scanf("%s", eq.type);

    printf("Brand: ");
    scanf("%s", eq.brand);

    printf("Color: ");
    scanf("%s", eq.color);

    printf("Last Inspection (day month year): ");
    scanf("%d %d %d", &eq.lastInspection.day,
          &eq.lastInspection.month, &eq.lastInspection.year);

    printf("Owner Type (1=Individual, 2=Company): ");
    scanf("%d", &eq.ownerType);

    printf("Owner Info: ");
    scanf("%s", eq.ownerInfo);

    return eq;
}

/* Function to display Equipment data */
void displayEquipment(Equipment eq)
{
    printf("| %-10s | %-8s | %-10s | %-8s | %02d-%02d-%04d | %-15s |\n",
           eq.regNumber, eq.type, eq.brand, eq.color,
           eq.lastInspection.day, eq.lastInspection.month,
           eq.lastInspection.year, eq.ownerInfo);
}

/* Function to compare equipment by registration number */
int compareByRegNumber(Equipment eq, const char *regNum)
{
    return strcmp(eq.regNumber, regNum) == 0;
}

#endif