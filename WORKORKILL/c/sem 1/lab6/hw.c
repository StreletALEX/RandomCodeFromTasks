#include <stdio.h>
void read_grades(double arr[], int *len)
{
    printf("Input number of grades\n");
    scanf("%d", len);

    for (int i = 0; i < *len; i++)
    {
        printf("Give me the grade at %d\n", i + 1);
        scanf("%lf", &arr[i]);
    }
}

void display_grades(double arr[], int len)
{
    printf("The grade are:\n");
    for (int i = 0; i < len; i++)
    {
        printf("Student %d = %.2lf\n", i + 1, arr[i]);
    }
    printf("\n");
}

double class_avrg(double grades[], int n)
{
    double sum, avg;
    for (int i = 0; i < n; i++)
    {
        sum += grades[i];
    }
    avg = sum / n;
    return avg;
}

int main()
{
    int option, len, grades[100];

    while (1)
    {
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            /* read_grades(grades, &len); */
            break;

        case 2:
            // display_grades(grades, len);
            break;

        case 3:
            // class_avrg(grades,len);
            break;

        case 4:
            // find_students(grades,len);
            break;

        case 5:
            return 0;

        default:
            printf("Invalid Input \n");
        }
    }

    return 0;
}