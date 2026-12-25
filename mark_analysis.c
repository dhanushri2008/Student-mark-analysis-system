#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX 50
#define SUBJECTS 5
#define NAME_LEN 30

int roll[MAX], marks[MAX][SUBJECTS];
char name[MAX][NAME_LEN];
int total[MAX];
float average[MAX];
int n;

/* Reads a complete integer line and rejects invalid or out-of-range input. */
int readInt(const char *prompt)
{
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended. Exiting program.\n");
            exit(EXIT_SUCCESS);
        }

        errno = 0;
        value = strtol(line, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end == line || *end != '\0' || errno == ERANGE ||
            value < INT_MIN || value > INT_MAX) {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }

        return (int)value;
    }
}

const char *getGrade(float avg)
{
    if (avg >= 90)
        return "A+";
    else if (avg >= 80)
        return "A";
    else if (avg >= 70)
        return "B";
    else if (avg >= 60)
        return "C";
    else if (avg >= 50)
        return "D";
    else
        return "F";
}

void readStudents(void)
{
    int i, j;
    char prompt[80];

    do {
        n = readInt("Enter number of students (1-50): ");
        if (n < 1 || n > MAX)
            printf("Invalid number of students. Enter a value from 1 to %d.\n", MAX);
    } while (n < 1 || n > MAX);

    for (i = 0; i < n; i++) {
        printf("\nStudent %d\n", i + 1);
        snprintf(prompt, sizeof(prompt), "Enter roll number: ");
        roll[i] = readInt(prompt);

        while (1) {
            printf("Enter name (single word, maximum %d characters): ", NAME_LEN - 1);
            if (fgets(name[i], sizeof(name[i]), stdin) == NULL) {
                printf("\nInput ended. Exiting program.\n");
                exit(EXIT_SUCCESS);
            }
            name[i][strcspn(name[i], "\n")] = '\0';
            if (name[i][0] != '\0' && strpbrk(name[i], " \t") == NULL)
                break;
            printf("Invalid name. Enter one non-empty word without spaces.\n");
        }

        total[i] = 0;
        for (j = 0; j < SUBJECTS; j++) {
            do {
                snprintf(prompt, sizeof(prompt), "Enter mark for subject %d (0-100): ", j + 1);
                marks[i][j] = readInt(prompt);
                if (marks[i][j] < 0 || marks[i][j] > 100)
                    printf("Invalid mark. Enter a value from 0 to 100.\n");
            } while (marks[i][j] < 0 || marks[i][j] > 100);

            total[i] += marks[i][j];
        }
        average[i] = total[i] / (float)SUBJECTS;
    }
}

void displayAll(void)
{
    int i, j;

    printf("\nROLL  NAME       ");
    for (j = 0; j < SUBJECTS; j++)
        printf("S%d   ", j + 1);
    printf("TOTAL  AVERAGE  GRADE\n");

    for (i = 0; i < n; i++) {
        printf("%-5d %-10s ", roll[i], name[i]);
        for (j = 0; j < SUBJECTS; j++)
            printf("%-4d ", marks[i][j]);
        printf("%-6d %-8.2f %s\n",
               total[i], average[i], getGrade(average[i]));
    }
}

void searchStudent(void)
{
    int key, i, found = 0, j;

    key = readInt("Enter roll number to search: ");

    for (i = 0; i < n; i++) {
        if (roll[i] == key) {
            printf("\nStudent found\n");
            printf("Roll number: %d\nName: %s\n", roll[i], name[i]);
            for (j = 0; j < SUBJECTS; j++)
                printf("Subject %d: %d\n", j + 1, marks[i][j]);
            printf("Total: %d\nAverage: %.2f\nGrade: %s\n",
                   total[i], average[i], getGrade(average[i]));
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student with roll number %d not found.\n", key);
}

void classAnalysis(void)
{
    int i, high = 0, low = 0;

    for (i = 1; i < n; i++) {
        if (average[i] > average[high])
            high = i;
        if (average[i] < average[low])
            low = i;
    }

    printf("\nHighest average: %s (Roll %d) - %.2f\n",
           name[high], roll[high], average[high]);
    printf("Lowest average : %s (Roll %d) - %.2f\n",
           name[low], roll[low], average[low]);
}

int main(void)
{
    int choice;

    readStudents();

    do {
        printf("\n===== STUDENT MARKS ANALYSIS SYSTEM =====\n");
        printf("1. Display all student results\n");
        printf("2. Search student by roll number\n");
        printf("3. Class analysis (highest and lowest)\n");
        printf("4. Exit\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                displayAll();
                break;
            case 2:
                searchStudent();
                break;
            case 3:
                classAnalysis();
                break;
            case 4:
                printf("Thank you.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
