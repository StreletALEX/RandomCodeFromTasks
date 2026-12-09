#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
// 3
// AB123 car Toyota red 10 5 2024 1 John
// CD456 truck Volvo blue 12 6 2023 2 CompanyX
// EF789 bus Mercedes white 3 9 2025 1 School
typedef struct
{
    int day, month, year;
} Date;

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

Equipment regi[MAX];
int n = 0;

// input and transfer to file
void createFile()
{
    FILE *f = fopen("experiment.txt", "w");
    if (!f)
    {
        printf("Error!\n");
        return;
    }

    printf("Number of records: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("\nRecord %d\n", i + 1);

        scanf("%s %s %s %s",
              regi[i].regNumber,
              regi[i].type,
              regi[i].brand,
              regi[i].color);

        scanf("%d %d %d",
              &regi[i].lastInspection.day,
              &regi[i].lastInspection.month,
              &regi[i].lastInspection.year);

        scanf("%d", &regi[i].ownerType);
        scanf("%s", regi[i].ownerInfo);

        fprintf(f, "%s %s %s %s %d %d %d %d %s\n",
                regi[i].regNumber, regi[i].type,
                regi[i].brand, regi[i].color,
                regi[i].lastInspection.day,
                regi[i].lastInspection.month,
                regi[i].lastInspection.year,
                regi[i].ownerType,
                regi[i].ownerInfo);
    }

    fclose(f);
    printf("Data saved!\n");
}

// display
void displayFile()
{
    FILE *f = fopen("experiment.txt", "r");
    if (!f)
    {
        printf("Error!\n");
        return;
    }

    Equipment temp;

    printf("\n--- DATA ---\n");
    // get data from file
    while (fscanf(f, "%s %s %s %s %d %d %d %d %s",
                  temp.regNumber, temp.type,
                  temp.brand, temp.color,
                  &temp.lastInspection.day,
                  &temp.lastInspection.month,
                  &temp.lastInspection.year,
                  &temp.ownerType,
                  temp.ownerInfo) != EOF)
    {
        // print
        printf("%s %s %s %s | %02d-%02d-%d | Owner: %s\n",
               temp.regNumber, temp.type,
               temp.brand, temp.color,
               temp.lastInspection.day,
               temp.lastInspection.month,
               temp.lastInspection.year,
               temp.ownerInfo);
    }

    fclose(f);
}

// calculate difference between dates
void calculateAge(Date d, int *y, int *m, int *dd)
{
    int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    time_t t = time(NULL);
    struct tm now = *localtime(&t);
    // current date
    int cy = now.tm_year + 1900;
    int cm = now.tm_mon + 1;
    int cd = now.tm_mday;

    // convert date in days
    int currentDays = cy * 365 + cd;

    for (int i = 0; i < cm - 1; i++)
        currentDays += monthDays[i];

    // if year is leap
    for (int i = 0; i < cy; i++)
        if ((i % 4 == 0 && i % 100 != 0) || (i % 400 == 0))
            currentDays++;

    // input data
    int inputDays = d.year * 365 + d.day;

    for (int i = 0; i < d.month - 1; i++)
        inputDays += monthDays[i];

    for (int i = 0; i < d.year; i++)
        if ((i % 4 == 0 && i % 100 != 0) || (i % 400 == 0))
            inputDays++;

    int diff = currentDays - inputDays;

    *y = diff / 365;
    diff %= 365;

    *m = diff / 30;
    *dd = diff % 30;
}
// sort by category
void sortData()
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (strcmp(regi[i].type, regi[j].type) < 0)
            {
                Equipment temp = regi[i];
                regi[i] = regi[j];
                regi[j] = temp;
            }
        }
    }
}

// scanf
void writeOutput()
{
    FILE *f = fopen("output.txt", "w");
    if (!f)
        return;

    sortData();

    for (int i = 0; i < n; i++)
    {
        int y, m, d;
        calculateAge(regi[i].lastInspection, &y, &m, &d);

        fprintf(f, "%s %s last check: %dY %dM %dD\n",
                regi[i].regNumber, regi[i].type,
                y, m, d);
    }

    fclose(f);
    printf("output.txt done.\n");
}

// insert data
void insertAtPosition()
{
    FILE *src = fopen("output.txt", "r");
    FILE *orig = fopen("experiment.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!src || !orig || !temp)
    {
        printf("Error!\n");
        return;
    }

    char block[256], line[256];

    int choice;
    printf("1.Beginning 2.End 3.Line: ");
    scanf("%d", &choice);

    int lineToInsert;
    int current = 1;

    printf("What line to insert: ");
    scanf("%d", &lineToInsert);

    // get line from output
    int found = 0;
    while (fgets(block, sizeof(block), src))
    {
        if (current == lineToInsert)
        {
            found = 1;
            break;
        }
        current++;
    }

    if (!found)
    {
        printf("Line not found. Using last line: \n");
    }

    if (choice == 1) // at the beginning
    {
        fputs(block, temp);
        while (fgets(line, sizeof(line), orig))
            fputs(line, temp);
    }
    else if (choice == 2) // at the end
    {
        while (fgets(line, sizeof(line), orig))
            fputs(line, temp);
        fputs(block, temp);
    }
    else // by line
    {
        int pos, i = 1;
        printf("Line: ");
        scanf("%d", &pos);

        while (fgets(line, sizeof(line), orig))
        {
            if (i == pos)
                fputs(block, temp);

            fputs(line, temp);
            i++;
        }

        if (pos >= i)
            fputs(block, temp);
    }

    fclose(src);
    fclose(orig);
    fclose(temp);

    remove("experiment.txt");
    rename("temp.txt", "experiment.txt");

    printf("Inserted!\n");
} // read mode
void openReadMode()
{
    FILE *f1 = fopen("experiment.txt", "r");
    FILE *f2 = fopen("output.txt", "r");

    if (f1 && f2)
        printf("Files opened in read mode.\n");

    if (f1)
        fclose(f1);
    if (f2)
        fclose(f2);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== MENU =====\n");
        printf("1. Create file\n");
        printf("2. Display file\n");
        printf("3. Calculate & save output\n");
        printf("4. Insert block\n");
        printf("5. Open read mode\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createFile();
            break;
        case 2:
            displayFile();
            break;
        case 3:
            writeOutput();
            break;
        case 4:
            insertAtPosition();
            break;
        case 5:
            openReadMode();
            break;
        }

    } while (choice != 0);
    return 0;
}