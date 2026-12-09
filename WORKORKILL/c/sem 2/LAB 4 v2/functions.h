#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void read_string(const char *prompt, char *buf, int max_len)
{
    printf("%s", prompt);
    if (fgets(buf, max_len, stdin))
        buf[strcspn(buf, "\n")] = '\0';
}

static int read_int(const char *prompt)
{
    int v;
    printf("%s", prompt);
    while (scanf("%d", &v) != 1)
    {
        printf("  [!] Not a valid number. Try again: ");
        while (getchar() != '\n')
            ;
    }
    while (getchar() != '\n')
        ;
    return v;
}

static void print_date(const Date *d)
{
    printf("%02d/%02d/%04d", d->day, d->month, d->year);
}

// return negative if a < b | pos if a > b
static int compare_dates(const Date *a, const Date *b)
{
    if (a->year != b->year)
        return a->year - b->year;
    if (a->month != b->month)
        return (int)a->month - (int)b->month;
    return (int)a->day - (int)b->day;
}

#ifdef VERSION_A
static Equipment *input_equipment(void)
{
    Equipment *ptr = (Equipment *)malloc(sizeof(Equipment));
    if (!ptr)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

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
        read_string("  Company identification code : ",
                    (*ptr).owner.id_code, sizeof((*ptr).owner.id_code));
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
#endif

#ifdef VERSION_B
static Equipment *input_equipment(void)
{
    Equipment *ptr = (Equipment *)malloc(sizeof(Equipment));
    if (!ptr)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    printf("\n--- Enter Equipment Data ---\n");

    ptr->reg_number = read_int("  Registration number : ");

    printf("  Equipment type\n");
    printf("    Options : tractor | seeder | sprayer | plow | harvester | other\n");
    read_string("  Enter type         : ", ptr->equip_type, sizeof(ptr->equip_type));
    read_string("  Brand              : ", ptr->brand, sizeof(ptr->brand));
    read_string("  Color              : ", ptr->color, sizeof(ptr->color));

    printf("  Last inspection date\n");
    ptr->last_inspection.day = (unsigned int)read_int("    Day   (1-31)      : ");
    ptr->last_inspection.month = (unsigned int)read_int("    Month (1-12)      : ");
    ptr->last_inspection.year = read_int("    Year              : ");

    printf("  Owner type\n");
    printf("    [0] Legal Entity    (company with identification code)\n");
    printf("    [1] Physical Person (name + surname)\n");
    ptr->owner.owner_type = (unsigned int)read_int("  Enter choice [0 or 1] : ");

    if (ptr->owner.owner_type == 0)
    {
        /* union branch 0: only id_code memory is used */
        read_string("  Company identification code : ",
                    ptr->owner.data.id_code, sizeof(ptr->owner.data.id_code));
    }
    else
    {
        /* union branch 1: only name+surname memory is used */
        read_string("  Owner first name  : ", ptr->owner.data.name, sizeof(ptr->owner.data.name));
        read_string("  Owner surname     : ", ptr->owner.data.surname, sizeof(ptr->owner.data.surname));
    }
    return ptr;
}
#endif // V B

static Equipment **input_all(int *n)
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

#ifdef VERSION_A
static void display_equipment(const Equipment *ptr)
{
    printf("  Reg. number     : %d\n", (*ptr).reg_number);
    printf("  Equipment type  : %s\n", (*ptr).equip_type);
    printf("  Brand           : %s\n", (*ptr).brand);
    printf("  Color           : %s\n", (*ptr).color);
    printf("  Last inspection : ");
    print_date(&(*ptr).last_inspection);
    printf("\n");
    if ((*ptr).owner.owner_type == 0)
        printf("  Owner           : Legal Entity    [ID: %s]\n", (*ptr).owner.id_code);
    else
        printf("  Owner           : Physical Person [%s %s]\n",
               (*ptr).owner.name, (*ptr).owner.surname);
}
#endif /* VERSION_A */

#ifdef VERSION_B
static void display_equipment(const Equipment *ptr)
{
    printf("  Reg. number     : %d\n", ptr->reg_number);
    printf("  Equipment type  : %s\n", ptr->equip_type);
    printf("  Brand           : %s\n", ptr->brand);
    printf("  Color           : %s\n", ptr->color);
    printf("  Last inspection : ");
    print_date(&ptr->last_inspection);
    printf("\n");
    if (ptr->owner.owner_type == 0)
        printf("  Owner           : Legal Entity    [ID: %s]\n",
               ptr->owner.data.id_code);
    else
        printf("  Owner           : Physical Person [%s %s]\n",
               ptr->owner.data.name,
               ptr->owner.data.surname);
}
#endif /* VERSION_B */

static void display_all(Equipment **arr, int n)
{
    printf("\n========== Equipment Registry (%d record(s)) ==========\n", n);
    for (int i = 0; i < n; i++)
    {
        printf("\n--- Record %d ---\n", i + 1);
        display_equipment(arr[i]);
    }
    printf("=======================================================\n");
}

static int compare_key(const Equipment *a, const Equipment *b)
{
    if (a->owner.owner_type != b->owner.owner_type)
        return (int)a->owner.owner_type - (int)b->owner.owner_type;
    return compare_dates(&a->last_inspection, &b->last_inspection);
}

// sorts
static void quick_sort(Equipment **arr, int low, int high)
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

static void sort_ascending(Equipment **arr, int n)
{
    quick_sort(arr, 0, n - 1);
    printf("\n[Sorted ASCENDING by owner type then inspection date  --  QuickSort]\n");
    display_all(arr, n);
}

static void sort_descending(Equipment **arr, int n)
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

#ifdef VERSION_A
static void modify_equipment(Equipment **arr, int n)
{
    int reg = read_int("\nEnter the registration number of the record to modify: ");
    Equipment *ptr = NULL;
    for (int i = 0; i < n; i++)
        if (arr[i]->reg_number == reg)
        {
            ptr = arr[i];
            break;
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
        (*ptr).reg_number = read_int("  New registration number : ");
        break;
    case 2:
        printf("  Options : tractor | seeder | sprayer | plow | harvester | other\n");
        read_string("  New equipment type : ", (*ptr).equip_type, sizeof((*ptr).equip_type));
        break;
    case 3:
        read_string("  New brand : ", (*ptr).brand, sizeof((*ptr).brand));
        break;
    case 4:
        read_string("  New color : ", (*ptr).color, sizeof((*ptr).color));
        break;
    case 5:
        printf("  New last inspection date\n");
        (*ptr).last_inspection.day = read_int("    Day   (1-31)      : ");
        (*ptr).last_inspection.month = read_int("    Month (1-12)      : ");
        (*ptr).last_inspection.year = read_int("    Year  (e.g. 2024) : ");
        break;
    case 6:
        printf("  New owner type\n");
        printf("    [0] Legal Entity    (company with identification code)\n");
        printf("    [1] Physical Person (name + surname)\n");
        (*ptr).owner.owner_type = read_int("  Enter choice [0 or 1] : ");
        if ((*ptr).owner.owner_type == 0)
        {
            read_string("  Company identification code : ",
                        (*ptr).owner.id_code, sizeof((*ptr).owner.id_code));
            (*ptr).owner.name[0] = '\0';
            (*ptr).owner.surname[0] = '\0';
        }
        else
        {
            (*ptr).owner.id_code[0] = '\0';
            read_string("  New first name : ", (*ptr).owner.name, sizeof((*ptr).owner.name));
            read_string("  New surname    : ", (*ptr).owner.surname, sizeof((*ptr).owner.surname));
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
#endif // V A

#ifdef VERSION_B
static void modify_equipment(Equipment **arr, int n)
{
    int reg = read_int("\nEnter the registration number of the record to modify: ");
    Equipment *ptr = NULL;
    for (int i = 0; i < n; i++)
        if (arr[i]->reg_number == reg)
        {
            ptr = arr[i];
            break;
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
        ptr->last_inspection.day = (unsigned int)read_int("    Day   (1-31)      : ");
        ptr->last_inspection.month = (unsigned int)read_int("    Month (1-12)      : ");
        ptr->last_inspection.year = read_int("    Year  (e.g. 2024) : ");
        break;
    case 6:
        printf("  New owner type\n");
        printf("    [0] Legal Entity    (company with identification code)\n");
        printf("    [1] Physical Person (name + surname)\n");
        ptr->owner.owner_type = (unsigned int)read_int("  Enter choice [0 or 1] : ");
        if (ptr->owner.owner_type == 0)
        {
            read_string("  Company identification code : ",
                        ptr->owner.data.id_code, sizeof(ptr->owner.data.id_code));
        }
        else
        {
            read_string("  New first name : ", ptr->owner.data.name, sizeof(ptr->owner.data.name));
            read_string("  New surname    : ", ptr->owner.data.surname, sizeof(ptr->owner.data.surname));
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
#endif // V2
// free memory
static void free_all(Equipment **arr, int n)
{
    for (int i = 0; i < n; i++)
        free(arr[i]);
    free(arr);
}
// MENU
static void run_program(const char *label)
{
    int n = 0;
    Equipment **registry = NULL;

    printf("\n  [%s]\n", label);

    int running = 1;
    while (running)
    {
        printf("\n--- MAIN MENU ---\n");
        printf("  [1] Input equipment records\n");
        printf("  [2] Display all records\n");
        printf("  [3] Sort ASCENDING  (owner type + inspection date)  [QuickSort]\n");
        printf("  [4] Sort DESCENDING (owner type + inspection date)  [InsertionSort]\n");
        printf("  [5] Modify a record\n");
        printf("  [0] Exit\n");
        int opt = read_int("Select option [0-5] : ");

        switch (opt)
        {
        case 1:
            if (registry)
                free_all(registry, n);
            registry = input_all(&n);
            printf("\n  [OK] %d record(s) entered successfully.\n", n);
            break;
        case 2:
            if (!registry || n == 0)
            {
                printf("  [!] No records yet.\n");
                break;
            }
            display_all(registry, n);
            break;
        case 3:
            if (!registry || n == 0)
            {
                printf("  [!] No records yet.\n");
                break;
            }
            sort_ascending(registry, n);
            break;
        case 4:
            if (!registry || n == 0)
            {
                printf("  [!] No records yet.\n");
                break;
            }
            sort_descending(registry, n);
            break;
        case 5:
            if (!registry || n == 0)
            {
                printf("  [!] No records yet.\n");
                break;
            }
            modify_equipment(registry, n);
            break;
        case 0:
            running = 0;
            break;
        default:
            printf("  [!] Unknown option. Enter 0-5.\n");
        }
    }
    if (registry)
        free_all(registry, n);
    printf("\nEND!\n");
}
