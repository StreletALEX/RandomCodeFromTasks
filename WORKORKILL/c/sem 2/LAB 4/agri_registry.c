
#include "structures.h"
#include "functions.h"

int main()
{
    int n = 0;
    Equipment **registry = NULL; // clear all data from array of structure

    printf("==========================================\n");
    printf("   Agricultural Equipment Registry\n");
    printf("==========================================\n");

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
            printf("  [!] Unknown option.\n");
        }
    }

    if (registry)
        free_all(registry, n);
    printf("\nEND!\n");
    return 0;
}
