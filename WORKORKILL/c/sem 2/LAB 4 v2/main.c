//

#include <stdio.h>
#include <stdlib.h>

void run_version_a(void);
void run_version_b(void);

int main()
{
    printf("==========================================\n");
    printf("   Agricultural Equipment Registry\n");
    printf("==========================================\n");
    printf("\nSelect program version:\n");
    printf("  [1] Version A  --  Standard          (STRUCT + (*ptr).field)\n");
    printf("  [2] Version B  --  Memory-Optimised  (UNION + Bit Fields + ptr->field)\n");

    int ver;
    printf("Enter choice [1 or 2] : ");
    while (scanf("%d", &ver) != 1 || (ver != 1 && ver != 2))
    {
        printf("  [!] Please enter 1 or 2: ");
        while (getchar() != '\n')
            ;
    }
    while (getchar() != '\n')
        ;

    if (ver == 1)
        run_version_a();
    else
        run_version_b();

    return 0;
}
