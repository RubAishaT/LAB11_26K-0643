#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct
{
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int compareIgnoreCase(const char *a, const char *b)
{
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b))
    {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int isValidRoll(const char *roll)
{
    int i, len = strlen(roll);
    if (len < 6 || len > 12)
        return 0;
    for (i = 0; i < len; i++)
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    return 1;
}

int findRoll(Seat *arr, int n, const char *roll)
{
    int i;
    for (i = 0; i < n; i++)
        if (compareIgnoreCase(arr[i].rollNumber, roll) == 0)
            return i;
    return -1;
}

void assignSeats(Seat *arr, int n, int cap)
{
    int i, j;
    Seat t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (compareIgnoreCase(arr[j].rollNumber, arr[j + 1].rollNumber) > 0)
            {
                t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
    for (i = 0; i < n; i++)
    {
        arr[i].hallNumber = i / cap + 1;
        sprintf(arr[i].seatNumber, "H%d-S%02d", arr[i].hallNumber, i % cap + 1);
    }
}

void displayPlan(Seat *arr, int n, int cap)
{
    int h, i, halls;
    if (n == 0)
    {
        printf("No students registered.\n");
        return;
    }
    halls = (n - 1) / cap + 1;
    for (h = 1; h <= halls; h++)
    {
        printf("---- Hall %d ----\n", h);
        for (i = 0; i < n; i++)
            if (arr[i].hallNumber == h)
                printf("%-10s %-15s %-20s\n", arr[i].seatNumber, arr[i].rollNumber, arr[i].studentName);
    }
}

int main()
{
    Seat *arr, *temp;
    int n = 0, cap, choice, idx, i;
    char nameBuf[100], rollBuf[100];

    arr = (Seat *)malloc(sizeof(Seat));
    if (arr == NULL)
        return 1;

    do
    {
        printf("Enter hall capacity: ");
        scanf("%d", &cap);
    } while (cap < 1);

    do
    {
        printf("\n1. Add student\n2. Remove student\n3. Search student\n4. Display seating plan\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter student name: ");
            scanf(" %99[^\n]", nameBuf);
            printf("Enter roll number: ");
            scanf(" %99s", rollBuf);

            if (!isValidRoll(rollBuf))
                printf("Invalid roll number.\n");
            else if (findRoll(arr, n, rollBuf) != -1)
                printf("Duplicate roll number rejected.\n");
            else
            {
                temp = (Seat *)realloc(arr, (n + 1) * sizeof(Seat));
                if (temp == NULL)
                {
                    printf("Memory error.\n");
                }
                else
                {
                    arr = temp;
                    arr[n].studentName = (char *)malloc(strlen(nameBuf) + 1);
                    strcpy(arr[n].studentName, nameBuf);
                    strcpy(arr[n].rollNumber, rollBuf);
                    n++;
                    assignSeats(arr, n, cap);
                    printf("Student added.\n");
                }
            }
        }
        else if (choice == 2)
        {
            printf("Enter roll number to remove: ");
            scanf(" %99s", rollBuf);
            idx = findRoll(arr, n, rollBuf);
            if (idx == -1)
                printf("Student not found.\n");
            else
            {
                free(arr[idx].studentName);
                for (i = idx; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n > 0)
                {
                    temp = (Seat *)realloc(arr, n * sizeof(Seat));
                    if (temp != NULL)
                        arr = temp;
                }
                assignSeats(arr, n, cap);
                printf("Student removed.\n");
            }
        }
        else if (choice == 3)
        {
            printf("Enter roll number to search: ");
            scanf(" %99s", rollBuf);
            idx = findRoll(arr, n, rollBuf);
            if (idx == -1)
                printf("Student not found.\n");
            else
                printf("%s : Seat %s (Hall %d)\n", arr[idx].studentName, arr[idx].seatNumber, arr[idx].hallNumber);
        }
        else if (choice == 4)
        {
            displayPlan(arr, n, cap);
        }
    } while (choice != 0);

    displayPlan(arr, n, cap);

    for (i = 0; i < n; i++)
        free(arr[i].studentName);
    free(arr);

    return 0;
}