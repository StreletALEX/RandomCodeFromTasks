#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// struct for courses
typedef struct
{
    char courseName[50];
    int numGrades;
    int grades[50];
    float average;
} Course;
// struct for students
typedef struct
{
    char studentName[50];
    int numCourses;
    Course courses[10];
    float overallAverage;
} Student;
// check if student exist
int studentExists(const Student students[], int count, char name[])
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(students[i].studentName, name) == 0)
        {
            return 1;
        }
    }
    return 0;
}
// avaible courses
char availableCourses[10][20] =
    {
        "math",
        "physics",
        "chemistry",
        "biology",
        "informatics",
        "history",
        "geography",
        "english",
        "economics",
        "philosophy"};
// print courses
void printAvailableCourses(char courses[][20], int count)
{
    printf("Available courses:\n");
    for (int i = 0; i < count; i++)
    {
        printf(" - %s\n", courses[i]);
    }
}
// remove courses if is selected already
void removeCourse(char courses[][20], int *count, char courseName[])
{
    for (int i = 0; i < *count; i++)
    {
        if (strcmp(courses[i], courseName) == 0)
        {
            for (int j = i; j < *count - 1; j++)
            {
                strcpy(courses[j], courses[j + 1]);
            }
            (*count)--;
            return;
        }
    }
}
// print menu
void MenuPrint()
{
    printf("\n====== STUDENT MANAGEMENT MENU ======\n");
    printf("1. Input from file\n");       // done
    printf("2. Input from keyboard\n");   // done
    printf("3. Display elements\n");      // done
    printf("4. Write to a file\n");       // done
    printf("5. Sort by student name\n");  // done
    printf("6. Sort by average grade\n"); // done
    printf("7. Delete a student\n");      // done
    printf("8. Modify an element\n");     // done
    printf("9. Filter students\n");       // done
    printf("0. Exit\n");                  // done
    printf("11. For load data from file\n");
    printf("=====================================\n");
    printf("Choose an option: ");
}
// modify capacity
void ensureCapacity(Student **studentsPtr, int *capacity, int count)
{
    /* GROW */
    if (count >= *capacity)
    {
        *capacity += 20;
    }
    /* less memory */
    else if (*capacity > 10 && (*capacity - count) >= 40)
    {
        *capacity = count + 20;
        if (*capacity < 10)
        {
            *capacity = 10;
        }
    }
    else
    {
        return;
    } // no resize needed

    Student *tmp = realloc(*studentsPtr, (*capacity) * sizeof(Student));
    if (!tmp)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    *studentsPtr = tmp;
}
// make upper to lower case
void toLowerCase(char str[])
{
    for (int i = 0; str[i]; i++)
    {
        str[i] = tolower((unsigned char)str[i]);
    }
}
// calculate avg
float Average(Student *s)
{
    float sum = 0;
    for (int i = 0; i < s->numCourses; i++)
        sum += s->courses[i].average;

    return sum / s->numCourses;
}
// check if course exist
int courseExists(Student *s, char courseName[])
{
    for (int i = 0; i < s->numCourses; i++)
    {
        if (strcmp(s->courses[i].courseName, courseName) == 0)
        {
            return 1;
        }
    }
    return 0;
}
// input from keyboard
void inputFromKeyboard(Student **students, int *count, int *capacity)
{
    ensureCapacity(students, capacity, *count);
    Student *s = &(*students)[*count];

    while (1)
    {
        printf("Student name: ");
        scanf("%49s", s->studentName);
        toLowerCase(s->studentName);

        if (studentExists(*students, *count, s->studentName))
            printf("Student already exists.\n");
        else
            break;
    }

    printf("Number of courses (max 10): ");
    scanf("%d", &s->numCourses);
    if (s->numCourses > 10)
        s->numCourses = 10;

    char pool[10][20];
    int poolCount = 10;
    for (int i = 0; i < 10; i++)
        strcpy(pool[i], availableCourses[i]);

    for (int i = 0; i < s->numCourses; i++)
    {
        Course *c = &s->courses[i];

        printAvailableCourses(pool, poolCount);

        while (1)
        {
            printf("Choose course: ");
            scanf("%49s", c->courseName);
            toLowerCase(c->courseName);

            int ok = 0;
            for (int j = 0; j < poolCount; j++)
                if (strcmp(pool[j], c->courseName) == 0)
                    ok = 1;

            if (ok)
            {
                removeCourse(pool, &poolCount, c->courseName);
                break;
            }
            printf("Invalid course.\n");
        }

        printf("Number of grades (max 50): ");
        scanf("%d", &c->numGrades);
        if (c->numGrades > 50)
            c->numGrades = 50;

        int sum = 0;
        for (int j = 0; j < c->numGrades; j++)
        {
            scanf("%d", &c->grades[j]);
            sum += c->grades[j];
        }
        c->average = (float)sum / c->numGrades;
    }

    s->overallAverage = Average(s);
    (*count)++;
}
// input from file
void inputFromFile(Student **students, int *count, int *capacity)
{
    FILE *file = fopen("input.txt", "r");
    if (!file)
    {
        printf("Cannot open input.txt\n");
        return;
    }

    while (!feof(file))
    {
        char studentName[50];
        int numCourses;

        if (fscanf(file, "%s %d", studentName, &numCourses) != 2)
            break;

        toLowerCase(studentName);

        // Skip duplicate students
        if (studentExists(*students, *count, studentName))
        {
            printf("Duplicate student '%s' skipped.\n", studentName);

            // Skip remaining courses and grades in file
            for (int i = 0; i < numCourses; i++)
            {
                char courseName[50];
                int numGrades;
                fscanf(file, "%s %d", courseName, &numGrades);
                for (int j = 0; j < numGrades; j++)
                    fscanf(file, "%*d"); // skip grades
            }
            continue;
        }

        // Ensure enough capacity
        ensureCapacity(students, capacity, *count);

        Student *s = &(*students)[*count];
        strcpy(s->studentName, studentName);
        s->numCourses = 0;

        for (int i = 0; i < numCourses; i++)
        {
            char courseName[50];
            int numGrades;

            if (fscanf(file, "%s %d", courseName, &numGrades) != 2)
                break;

            toLowerCase(courseName);

            // Skip duplicate courses
            if (courseExists(s, courseName))
            {
                printf("Duplicate course '%s' for student '%s' skipped.\n",
                       courseName, studentName);
                for (int j = 0; j < numGrades; j++)
                    fscanf(file, "%*d");
                continue;
            }

            Course *c = &s->courses[s->numCourses];
            strcpy(c->courseName, courseName);
            c->numGrades = numGrades;

            int sum = 0;
            for (int j = 0; j < numGrades; j++)
            {
                fscanf(file, "%d", &c->grades[j]);
                sum += c->grades[j];
            }

            c->average = (float)sum / c->numGrades;
            s->numCourses++;
        }

        s->overallAverage = Average(s);
        (*count)++;
    }

    fclose(file);
    printf("Data loaded from input.txt successfully.\n");
}
// display students
void displayStudents(const Student students[], int count)
{
    if (count == 0)
    {
        printf("No students available.\n");
        return;
    }

    printf("\n===== LIST OF STUDENTS =====\n");
    for (int i = 0; i < count; i++)
    {
        printf("%d. %s\n", i + 1, students[i].studentName);
    }

    printf("============================\n");

    for (int i = 0; i < count; i++)
    {
        printf("\n----------------------------------\n");
        printf("Student: %s\n", students[i].studentName);
        printf("Overall average: %.2f\n", students[i].overallAverage);

        for (int j = 0; j < students[i].numCourses; j++)
        {
            Course c = students[i].courses[j];

            printf("\n  Course: %s\n", c.courseName);
            printf("  Grades: ");

            for (int k = 0; k < c.numGrades; k++)
            {
                printf("%d ", c.grades[k]);
            }

            printf("\n  Course average: %.2f\n", c.average);
        }
    }

    printf("\n----------------------------------\n");
}
// load data from output
void loadFromOutput(Student **students, int *count, int *capacity)
{
    FILE *file = fopen("output.txt", "r");
    if (!file)
    {
        printf("No output.txt found. Starting with empty data.\n");
        *count = 0;
        return;
    }

    *count = 0;

    while (!feof(file))
    {
        char studentName[50];
        int numCourses;

        if (fscanf(file, "%s %d", studentName, &numCourses) != 2)
            break;

        ensureCapacity(students, capacity, *count);

        Student *s = &(*students)[*count];
        strcpy(s->studentName, studentName);
        toLowerCase(s->studentName);

        s->numCourses = numCourses;

        for (int i = 0; i < numCourses; i++)
        {
            Course *c = &s->courses[i];
            fscanf(file, "%s %d", c->courseName, &c->numGrades);
            toLowerCase(c->courseName);

            int sum = 0;
            for (int j = 0; j < c->numGrades; j++)
            {
                fscanf(file, "%d", &c->grades[j]);
                sum += c->grades[j];
            }
            c->average = (float)sum / c->numGrades;
        }

        s->overallAverage = Average(s);
        (*count)++;
    }

    fclose(file);
    printf("Data loaded from output.txt successfully.\n");
}
// write data output
void writeToFile(Student *students, int count)
{
    FILE *file = fopen("output.txt", "w");
    if (!file)
    {
        printf("Cannot open output.txt\n");
        return;
    }
    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%s %d\n", students[i].studentName, students[i].numCourses);
        for (int j = 0; j < students[i].numCourses; j++)
        {
            Course c = students[i].courses[j];
            fprintf(file, "%s %d", c.courseName, c.numGrades);
            for (int k = 0; k < c.numGrades; k++)
                fprintf(file, " %d", c.grades[k]);
            fprintf(file, "\n");
        }
    }
    fclose(file);
    printf("Data written to output.txt\n");
}
// sort by name
void sortByName(Student students[], int count)
{
    Student temp;
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (strcmp(students[i].studentName,
                       students[j].studentName) > 0)
            {
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}
// sort by avg
void sortByAverage(Student students[], int count)
{
    Student temp;
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (students[i].overallAverage <
                students[j].overallAverage)
            {
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}
// clear a buffer
void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
// delete a student
void deleteStudent(Student students[], int *count)
{
    if (*count == 0)
    {
        printf("No students to delete.\n");
        return;
    }

    int choice;

    printf("\n===== STUDENTS AVAILABLE FOR DELETION =====\n");
    for (int i = 0; i < *count; i++)
    {
        printf("%d. %s\n", i + 1, students[i].studentName);
    }
    printf("===========================================\n");

    printf("Select student number to delete (0 to cancel): ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input. Please enter a number.\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer(); // remove leftover newline

    if (choice == 0)
    {
        printf("Deletion canceled.\n");
        return;
    }

    if (choice < 1 || choice > *count)
    {
        printf("Invalid selection.\n");
        return;
    }

    int index = choice - 1;
    printf("Student '%s' deleted.\n", students[index].studentName);

    for (int i = index; i < *count - 1; i++)
    {
        students[i] = students[i + 1];
    }

    (*count)--;
}
// modify a student
void modifyStudent(Student students[], int count)
{
    if (count == 0)
    {
        printf("No students to modify.\n");
        return;
    }

    int choice;

    printf("\n===== STUDENTS AVAILABLE FOR MODIFICATION =====\n");
    for (int i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, students[i].studentName);

    printf("==============================================\n");
    printf("Select student number to modify (0 to cancel): ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (choice == 0)
    {
        printf("Modification canceled.\n");
        return;
    }

    if (choice < 1 || choice > count)
    {
        printf("Invalid selection.\n");
        return;
    }

    Student *s = &students[choice - 1];

    printf("\nModifying student: %s\n", s->studentName);

    s->numCourses = 0;

    char coursePool[10][20];
    int coursePoolCount = 10;
    for (int i = 0; i < 10; i++)
        strcpy(coursePool[i], availableCourses[i]);

    printf("Enter new number of courses (max 10): ");

    if (scanf("%d", &s->numCourses) != 1 || s->numCourses < 1 || s->numCourses > 10)
    {
        printf("Invalid number of courses.\n");
        clearInputBuffer();
        s->numCourses = 0;
        return;
    }
    clearInputBuffer();

    for (int i = 0; i < s->numCourses; i++)
    {
        Course *c = &s->courses[i];

        printAvailableCourses(coursePool, coursePoolCount);

        while (1)
        {
            printf("Choose course: ");

            if (scanf("%19s", c->courseName) != 1)
            {
                printf("Invalid input.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();

            toLowerCase(c->courseName);

            int found = 0;
            for (int j = 0; j < coursePoolCount; j++)
            {
                if (strcmp(coursePool[j], c->courseName) == 0)
                {
                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Invalid or duplicate course.\n");
            else
            {
                removeCourse(coursePool, &coursePoolCount, c->courseName);
                break;
            }
        }

        printf("Number of grades: ");
        if (scanf("%d", &c->numGrades) != 1 || c->numGrades < 1)
        {
            printf("Invalid number of grades.\n");
            clearInputBuffer();
            i--;
            continue;
        }
        clearInputBuffer();

        int sum = 0;
        for (int j = 0; j < c->numGrades; j++)
        {
            printf("Grade %d: ", j + 1);
            if (scanf("%d", &c->grades[j]) != 1)
            {
                printf("Invalid grade.\n");
                clearInputBuffer();
                j--;
                continue;
            }
            clearInputBuffer();
            sum += c->grades[j];
        }

        c->average = (float)sum / c->numGrades;
    }

    s->overallAverage = Average(s);

    printf("Student data updated successfully.\n");
}
// filter for students
void filterStudents(const Student students[], int count)
{
    if (count == 0)
    {
        printf("No students available.\n");
        return;
    }

    int option;
    float value;
    char courseName[50];

    printf("\n====== FILTER STUDENTS ======\n");
    printf("1. By specific course\n");
    printf("2. By average grade >= value\n");
    printf("3. By average grade <= value\n");
    printf("Choose option: ");
    scanf("%d", &option);

    switch (option)
    {

    // filter by courses
    case 1:
        printf("\nAvailable courses:\n");

        /* Print unique courses */
        char printed[100][50];
        int printedCount = 0;

        for (int i = 0; i < count; i++)
        {
            for (int j = 0; j < students[i].numCourses; j++)
            {
                int exists = 0;
                for (int k = 0; k < printedCount; k++)
                {
                    if (strcmp(printed[k],
                               students[i].courses[j].courseName) == 0)
                    {
                        exists = 1;
                        break;
                    }
                }
                if (!exists)
                {
                    strcpy(printed[printedCount++],
                           students[i].courses[j].courseName);
                    printf(" - %s\n", students[i].courses[j].courseName);
                }
            }
        }

        printf("Enter course name: ");
        getchar(); // consume leftover newline
        fgets(courseName, sizeof(courseName), stdin);
        courseName[strcspn(courseName, "\n")] = 0; // remove newline
        toLowerCase(courseName);

        printf("\nStudents enrolled in '%s':\n", courseName);

        int found = 0;
        for (int i = 0; i < count; i++)
        {
            for (int j = 0; j < students[i].numCourses; j++)
            {
                if (strcmp(students[i].courses[j].courseName, courseName) == 0)
                {
                    printf(" - %s\n", students[i].studentName);
                    found = 1;
                    break;
                }
            }
        }

        if (!found)
        {
            printf("No students found for this course.\n");
        }
        break;

    // filter by avg bigger than X
    case 2:
        printf("Enter minimum average: ");
        scanf("%f", &value);

        printf("\nStudents with average >= %.2f:\n", value);
        found = 0;

        for (int i = 0; i < count; i++)
        {
            if (students[i].overallAverage >= value)
            {
                printf(" - %s (%.2f)\n", students[i].studentName, students[i].overallAverage);
                found = 1;
            }
        }

        if (!found)
        {
            printf("No students match this condition.\n");
        }
        break;

    // filter by avg smaller than X
    case 3:
        printf("Enter maximum average: ");
        scanf("%f", &value);

        printf("\nStudents with average <= %.2f:\n", value);
        found = 0;

        for (int i = 0; i < count; i++)
        {
            if (students[i].overallAverage <= value)
            {
                printf(" - %s (%.2f)\n", students[i].studentName, students[i].overallAverage);
                found = 1;
            }
        }

        if (!found)
        {
            printf("No students match this condition.\n");
        }
        break;

    default:
        printf("Invalid filter option.\n");
    }
}

int main()
{
    Student *students = malloc(10 * sizeof(Student));
    if (!students)
    {
        printf("Memory allocation failed\n");
        return 1;
    }
    int studentCount = 0;
    int studentCapacity = 10;
    int choice;
    do
    {
        MenuPrint();
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: // input File
            inputFromFile(&students, &studentCount, &studentCapacity);
            break;
        case 2: // input Keyboard
            inputFromKeyboard(&students, &studentCount, &studentCapacity);
            break;
        case 3: // Display
            displayStudents(students, studentCount);
            break;
        case 4: // Save to file
            writeToFile(students, studentCount);
            break;
        case 5: // sort by name
            sortByName(students, studentCount);
            printf("Sorted by name.\n");
            displayStudents(students, studentCount);
            break;
        case 6: // sort by avg
            sortByAverage(students, studentCount);
            printf("Sorted by average.\n");
            displayStudents(students, studentCount);
            break;
        case 7: // delete student
            deleteStudent(students, &studentCount);
            ensureCapacity(&students, &studentCapacity, studentCount);
            break;
        case 8: // modify a student
            modifyStudent(students, studentCount);
            break;
        case 9: // filter
            filterStudents(students, studentCount);
            break;
        case 0: // exit
            printf("Exiting program.\n");
            break;
        case 11: // load data base
            loadFromOutput(&students, &studentCount, &studentCapacity);
            break;
        default:
            printf("Invalid option.\n");
        }

    } while (choice != 0);
    free(students);

    return 0;
}
// end