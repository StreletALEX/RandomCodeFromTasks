#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"

void read_string(const char *prompt, char *buf, int max_len)
{
    printf("%s", prompt);
    if (fgets(buf, max_len, stdin))
        buf[strcspn(buf, "\n")] = '\0';
}

int read_int(const char *prompt)
{
    int v;
    printf("%s", prompt);
    while (scanf("%d", &v) != 1)
    {
        printf("  [!] Not a valid number. Try again: ");
        while (getchar() != '\n')
            ; // delete empty
    }
    while (getchar() != '\n')
        ; // delete empty
    return v;
}

// print date from struct
void print_date(const Date *d)
{
    printf("%02d/%02d/%04d", d->day, d->month, d->year);
}

// return negative if a < b | positive if a > b
int compare_dates(const Date *a, const Date *b)
{
    if (a->year != b->year)
        return a->year - b->year;
    if (a->month != b->month)
        return a->month - b->month;
    return a->day - b->day;
}

Equipment *input_equipment(void)
{
    Equipment *ptr = (Equipment *)malloc(sizeof(Equipment));
    if (!ptr)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    } // memory alocation

    printf("\n--- Enter Equipment Data ---\n");

    (*ptr).reg_number = read_int("  Registration number : ");

    printf("  Equipment type\n");
    printf("    Options : tractor | seeder | sprayer | plow | harvester | other\n");
    read_string("  Enter type         : ", (*ptr).equip_type, sizeof((*ptr).equip_type));

    read_string("  Brand              : ", (*ptr).brand, sizeof((*ptr).brand));
    read_string("  Color              : ", (*ptr).color, sizeof((*ptr).color));

    printf("  Last inspection date\n");
    (*ptr).last_inspection.day = read_int("    Day   (1-31)      : ");
    (*ptr).last_inspection.month = read_int("    Month (1-12)      : ");
    (*ptr).last_inspection.year = read_int("    Year              : ");

    printf("  Owner type\n");
    printf("    [0] Legal Entity    (company with identification code)\n");
    printf("    [1] Physical Person (name + surname)\n");
    (*ptr).owner.owner_type = read_int("  Enter choice [0 or 1] : ");

    if ((*ptr).owner.owner_type == 0)
    {
        read_string("  Company identification code : ", (*ptr).owner.id_code, sizeof((*ptr).owner.id_code));
        (*ptr).owner.name[0] = '\0';
        (*ptr).owner.surname[0] = '\0';
    }
    else
    {
        (*ptr).owner.id_code[0] = '\0';
        read_string("  Owner first name  : ", (*ptr).owner.name, sizeof((*ptr).owner.name));
        read_string("  Owner surname     : ", (*ptr).owner.surname, sizeof((*ptr).owner.surname));
    }

    return ptr;
}

Equipment **input_all(int *n)
{
    *n = read_int("\nHow many equipment records to enter? ");
    Equipment **arr = (Equipment **)malloc(*n * sizeof(Equipment *));
    if (!arr)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    for (int i = 0; i < *n; i++)
    {
        printf("\n[Record %d of %d]", i + 1, *n);
        arr[i] = input_equipment();
    }
    return arr;
}

void display_equipment(const Equipment *ptr)
{
    printf("  Reg. number     : %d\n", (*ptr).reg_number);
    printf("  Equipment type  : %s\n", (*ptr).equip_type);
    printf("  Brand           : %s\n", (*ptr).brand);
    printf("  Color           : %s\n", (*ptr).color);
    printf("  Last inspection : ");
    print_date(&(*ptr).last_inspection);
    printf("\n");

    if ((*ptr).owner.owner_type == 0)
    {
        printf("  Owner           : Legal Entity    [ID: %s]\n", (*ptr).owner.id_code);
    }
    else
    {
        printf("  Owner           : Physical Person [%s %s]\n",
               (*ptr).owner.name, (*ptr).owner.surname);
    }
}

// display all records
void display_all(Equipment **arr, int n)
{
    printf("\n========== Equipment Registry (%d record(s)) ==========\n", n);
    for (int i = 0; i < n; i++)
    {
        printf("\n--- Record %d ---\n", i + 1);
        display_equipment(arr[i]);
    }
    printf("=======================================================\n");
}
// comparation betwen owner types and also date
int compare_key(const Equipment *a, const Equipment *b)
{
    if (a->owner.owner_type != b->owner.owner_type)
        return a->owner.owner_type - b->owner.owner_type;
    return compare_dates(&a->last_inspection, &b->last_inspection);
}

void quick_sort(Equipment **arr, int low, int high)
{
    if (low >= high)
        return;

    Equipment *pivot = arr[(low + high) / 2];
    int i = low, j = high;

    while (i <= j)
    {
        while (compare_key(arr[i], pivot) < 0)
            i++;
        while (compare_key(arr[j], pivot) > 0)
            j--;
        if (i <= j)
        {
            Equipment *tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }
    quick_sort(arr, low, j);
    quick_sort(arr, i, high);
}

void sort_ascending(Equipment **arr, int n)
{
    quick_sort(arr, 0, n - 1);
    printf("\n[Sorted ASCENDING by owner type then inspection date  --  QuickSort]\n");
    display_all(arr, n);
}

void sort_descending(Equipment **arr, int n)
{
    for (int i = 1; i < n; i++)
    {
        Equipment *key = arr[i];
        int j = i - 1;
        while (j >= 0 && compare_key(arr[j], key) < 0)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    printf("\n[Sorted DESCENDING by owner type then inspection date  --  InsertionSort]\n");
    display_all(arr, n);
}

void modify_equipment(Equipment **arr, int n)
{
    int reg = read_int("\nEnter the registration number of the record to modify: ");
    Equipment *ptr = NULL;
    for (int i = 0; i < n; i++)
    {
        if (arr[i]->reg_number == reg)
        {
            ptr = arr[i];
            break;
        }
    }
    if (!ptr)
    {
        printf("  [!] No record found with registration number %d.\n", reg);
        return;
    }

    printf("\nCurrent data for record #%d:\n", reg);
    display_equipment(ptr);

    printf("\nWhich field would you like to modify?\n");
    printf("  [1] Registration number\n");
    printf("  [2] Equipment type\n");
    printf("  [3] Brand\n");
    printf("  [4] Color\n");
    printf("  [5] Last inspection date\n");
    printf("  [6] Owner information\n");
    int choice = read_int("Enter choice [1-6] : ");

    switch (choice)
    {

    case 1:
        ptr->reg_number = read_int("  New registration number : ");
        break;

    case 2:
        printf("  Options : tractor | seeder | sprayer | plow | harvester | other\n");
        read_string("  New equipment type : ", ptr->equip_type, sizeof(ptr->equip_type));
        break;

    case 3:
        read_string("  New brand : ", ptr->brand, sizeof(ptr->brand));
        break;

    case 4:
        read_string("  New color : ", ptr->color, sizeof(ptr->color));
        break;

    case 5:
        printf("  New last inspection date\n");
        ptr->last_inspection.day = read_int("    Day   (1-31)      : ");
        ptr->last_inspection.month = read_int("    Month (1-12)      : ");
        ptr->last_inspection.year = read_int("    Year  (e.g. 2024) : ");
        break;

    case 6:
        printf("  New owner type\n");
        printf("    [0] Legal Entity    (company with identification code)\n");
        printf("    [1] Physical Person (name + surname)\n");
        ptr->owner.owner_type = read_int("  Enter choice [0 or 1] : ");
        if (ptr->owner.owner_type == 0)
        {
            read_string("  Company identification code : ", ptr->owner.id_code, sizeof(ptr->owner.id_code));
            ptr->owner.name[0] = '\0';
            ptr->owner.surname[0] = '\0';
        }
        else
        {
            ptr->owner.id_code[0] = '\0';
            read_string("  New owner first name : ", ptr->owner.name, sizeof(ptr->owner.name));
            read_string("  New owner surname    : ", ptr->owner.surname, sizeof(ptr->owner.surname));
        }
        break;

    default:
        printf("  [!] Invalid choice – no changes made.\n");
        return;
    }

    printf("\n  [OK] Record updated successfully.\n");
    printf("Updated record:\n");
    display_equipment(ptr);
}

// free all allocated memory
void free_all(Equipment **arr, int n)
{
    for (int i = 0; i < n; i++)
        free(arr[i]);
    free(arr);
}

#endif
