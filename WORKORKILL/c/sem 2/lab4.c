/*
 * Agricultural Equipment Registry
 * Procedural C program using structures, pointers, and dynamic memory allocation.
 * Implements: input, display, QuickSort (asc) + InsertionSort (desc), and modification.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─────────────────────────────────────────────
   1.  DATA STRUCTURES
───────────────────────────────────────────── */

typedef struct
{
    int day;
    int month;
    int year;
} Date;

/* Owner type: 0 = legal entity, 1 = physical person */
typedef struct
{
    int owner_type;   /* 0 = Legal Entity, 1 = Physical Person */
    char id_code[32]; /* identification code (legal entity) */
    char name[64];    /* first name (physical person)        */
    char surname[64]; /* surname   (physical person)         */
} Owner;

typedef struct
{
    int reg_number;       /* registration number                 */
    char equip_type[32];  /* tractor / seeder / sprayer / plow … */
    char brand[32];       /* brand name                          */
    char color[24];       /* color                               */
    Date last_inspection; /* date of last technical inspection   */
    Owner owner;          /* owner info                          */
} Equipment;

/* ─────────────────────────────────────────────
   2.  HELPER UTILITIES
───────────────────────────────────────────── */

/* Safe single-line string read – strips trailing newline */
void read_string(const char *prompt, char *buf, int max_len)
{
    printf("%s", prompt);
    if (fgets(buf, max_len, stdin))
    {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

/* Read a positive integer from stdin */
int read_int(const char *prompt)
{
    int v;
    printf("%s", prompt);
    while (scanf("%d", &v) != 1)
    {
        printf("  Invalid input. Try again: ");
        while (getchar() != '\n')
            ; /* flush */
    }
    while (getchar() != '\n')
        ; /* flush trailing newline */
    return v;
}

/* Print a single Date as DD/MM/YYYY */
void print_date(const Date *d)
{
    printf("%02d/%02d/%04d", d->day, d->month, d->year);
}

/* Compare two Date values.  Returns negative / 0 / positive */
int compare_dates(const Date *a, const Date *b)
{
    if (a->year != b->year)
        return a->year - b->year;
    if (a->month != b->month)
        return a->month - b->month;
    return a->day - b->day;
}

/* ─────────────────────────────────────────────
   3.  FUNCTION 1 – INPUT FROM KEYBOARD
───────────────────────────────────────────── */

/*
 * Allocate and fill one Equipment record from keyboard.
 * Returns a heap-allocated pointer; caller owns it.
 */
Equipment *input_equipment(void)
{
    Equipment *ptr = (Equipment *)malloc(sizeof(Equipment));
    if (!ptr)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    printf("\n--- Enter Equipment Data ---\n");
    (*ptr).reg_number = read_int("  Registration number : ");
    read_string("  Equipment type (tractor/seeder/sprayer/plow/…) : ",
                (*ptr).equip_type, sizeof((*ptr).equip_type));
    read_string("  Brand  : ", (*ptr).brand, sizeof((*ptr).brand));
    read_string("  Color  : ", (*ptr).color, sizeof((*ptr).color));

    printf("  Last inspection date –\n");
    (*ptr).last_inspection.day = read_int("    Day   : ");
    (*ptr).last_inspection.month = read_int("    Month : ");
    (*ptr).last_inspection.year = read_int("    Year  : ");

    printf("  Owner type  [0 = Legal Entity | 1 = Physical Person] : ");
    (*ptr).owner.owner_type = read_int("");

    if ((*ptr).owner.owner_type == 0)
    {
        read_string("  Company identification code : ",
                    (*ptr).owner.id_code, sizeof((*ptr).owner.id_code));
        (*ptr).owner.name[0] = '\0';
        (*ptr).owner.surname[0] = '\0';
    }
    else
    {
        read_string("  Owner name    : ", (*ptr).owner.name, sizeof((*ptr).owner.name));
        read_string("  Owner surname : ", (*ptr).owner.surname, sizeof((*ptr).owner.surname));
        (*ptr).owner.id_code[0] = '\0';
    }

    return ptr;
}

/*
 * Ask the user how many records to enter, allocate an array of
 * Equipment pointers, and populate each one.
 * n – output parameter: number of records read.
 */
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

/* ─────────────────────────────────────────────
   4.  FUNCTION 2 – DISPLAY
───────────────────────────────────────────── */

void display_equipment(const Equipment *ptr)
{
    printf("  Reg. number    : %d\n", (*ptr).reg_number);
    printf("  Type           : %s\n", (*ptr).equip_type);
    printf("  Brand          : %s\n", (*ptr).brand);
    printf("  Color          : %s\n", (*ptr).color);
    printf("  Last inspection: ");
    print_date(&(*ptr).last_inspection);
    printf("\n");

    if ((*ptr).owner.owner_type == 0)
    {
        printf("  Owner          : Legal Entity  [ID: %s]\n", (*ptr).owner.id_code);
    }
    else
    {
        printf("  Owner          : Physical Person  [%s %s]\n",
               (*ptr).owner.name, (*ptr).owner.surname);
    }
}

void display_all(Equipment **arr, int n)
{
    printf("\n========== Equipment Registry (%d records) ==========\n", n);
    for (int i = 0; i < n; i++)
    {
        printf("\n--- Record %d ---\n", i + 1);
        display_equipment(arr[i]);
    }
    printf("=====================================================\n");
}

/* ─────────────────────────────────────────────
   5.  FUNCTION 3 – SORTING
   3a. QuickSort  – ASCENDING  by (owner_type, then last_inspection date)
   3b. InsertSort – DESCENDING by (owner_type, then last_inspection date)
───────────────────────────────────────────── */

/* Primary key: owner_type; secondary key: inspection date */
int compare_key(const Equipment *a, const Equipment *b)
{
    if (a->owner.owner_type != b->owner.owner_type)
        return a->owner.owner_type - b->owner.owner_type;
    return compare_dates(&a->last_inspection, &b->last_inspection);
}

/* ── QuickSort (ascending) ── */
void quick_sort(Equipment **arr, int low, int high)
{
    if (low >= high)
        return;

    /* Pivot = middle element */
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
    printf("\n[Sorted ASCENDING by owner type then inspection date – QuickSort]\n");
    display_all(arr, n);
}

/* ── InsertionSort (descending) ── */
void sort_descending(Equipment **arr, int n)
{
    for (int i = 1; i < n; i++)
    {
        Equipment *key = arr[i];
        int j = i - 1;
        /* shift elements that are LESS than key (we want descending) */
        while (j >= 0 && compare_key(arr[j], key) < 0)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    printf("\n[Sorted DESCENDING by owner type then inspection date – InsertionSort]\n");
    display_all(arr, n);
}

/* ─────────────────────────────────────────────
   6.  FUNCTION 4 – MODIFICATION
   Criterion: registration number (unique identifier)
   Field to modify: chosen by the user from a menu
───────────────────────────────────────────── */

void modify_equipment(Equipment **arr, int n)
{
    int reg = read_int("\nEnter the registration number of the record to modify: ");

    /* Find the record */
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
        printf("Record with registration number %d not found.\n", reg);
        return;
    }

    printf("\nCurrent data:\n");
    display_equipment(ptr);

    printf("\nWhat field would you like to modify?\n");
    printf("  1. Registration number\n");
    printf("  2. Equipment type\n");
    printf("  3. Brand\n");
    printf("  4. Color\n");
    printf("  5. Last inspection date\n");
    printf("  6. Owner (complete)\n");
    int choice = read_int("Choice [1-6]: ");

    switch (choice)
    {
    case 1:
        ptr->reg_number = read_int("  New registration number: ");
        break;
    case 2:
        read_string("  New equipment type: ", ptr->equip_type, sizeof(ptr->equip_type));
        break;
    case 3:
        read_string("  New brand: ", ptr->brand, sizeof(ptr->brand));
        break;
    case 4:
        read_string("  New color: ", ptr->color, sizeof(ptr->color));
        break;
    case 5:
        ptr->last_inspection.day = read_int("  New day   : ");
        ptr->last_inspection.month = read_int("  New month : ");
        ptr->last_inspection.year = read_int("  New year  : ");
        break;
    case 6:
        printf("  Owner type [0 = Legal Entity | 1 = Physical Person]: ");
        ptr->owner.owner_type = read_int("");
        if (ptr->owner.owner_type == 0)
        {
            read_string("  Company identification code: ",
                        ptr->owner.id_code, sizeof(ptr->owner.id_code));
            ptr->owner.name[0] = '\0';
            ptr->owner.surname[0] = '\0';
        }
        else
        {
            read_string("  Owner name    : ", ptr->owner.name, sizeof(ptr->owner.name));
            read_string("  Owner surname : ", ptr->owner.surname, sizeof(ptr->owner.surname));
            ptr->owner.id_code[0] = '\0';
        }
        break;
    default:
        printf("Invalid choice – no changes made.\n");
        return;
    }

    printf("\nRecord updated successfully.\n");
    printf("Updated record:\n");
    display_equipment(ptr);
}

/* ─────────────────────────────────────────────
   7.  FREE MEMORY
───────────────────────────────────────────── */

void free_all(Equipment **arr, int n)
{
    for (int i = 0; i < n; i++)
        free(arr[i]);
    free(arr);
}

/* ─────────────────────────────────────────────
   8.  MAIN
───────────────────────────────────────────── */

int main()
{
    int n = 0;
    Equipment **registry = NULL;

    printf("========================================\n");
    printf("  Agricultural Equipment Registry\n");
    printf("========================================\n");

    int running = 1;
    while (running)
    {
        printf("\n--- MAIN MENU ---\n");
        printf("  1. Input equipment records\n");
        printf("  2. Display all records\n");
        printf("  3. Sort ASCENDING  (owner type + date) [QuickSort]\n");
        printf("  4. Sort DESCENDING (owner type + date) [InsertionSort]\n");
        printf("  5. Modify a record\n");
        printf("  0. Exit\n");
        int opt = read_int("Select option: ");

        switch (opt)
        {
        case 1:
            if (registry)
                free_all(registry, n); /* replace previous data */
            registry = input_all(&n);
            printf("\n%d record(s) entered successfully.\n", n);
            break;
        case 2:
            if (!registry || n == 0)
            {
                printf("No records. Please input data first.\n");
                break;
            }
            display_all(registry, n);
            break;
        case 3:
            if (!registry || n == 0)
            {
                printf("No records. Please input data first.\n");
                break;
            }
            sort_ascending(registry, n);
            break;
        case 4:
            if (!registry || n == 0)
            {
                printf("No records. Please input data first.\n");
                break;
            }
            sort_descending(registry, n);
            break;
        case 5:
            if (!registry || n == 0)
            {
                printf("No records. Please input data first.\n");
                break;
            }
            modify_equipment(registry, n);
            break;
        case 0:
            running = 0;
            break;
        default:
            printf("Unknown option. Please try again.\n");
        }
    }

    if (registry)
        free_all(registry, n);
    printf("\nGoodbye!\n");
    return 0;
}