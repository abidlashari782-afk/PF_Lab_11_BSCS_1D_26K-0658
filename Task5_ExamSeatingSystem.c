/* Lab 11 - Task 5: Student Exam Seating System (DMA) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;      /* allocated to its exact length */
    char  rollNumber[15];
    char  seatNumber[12];   /* e.g. "H2-S07" */
    int   hallNumber;
} Seat;

/* 2. Roll number must be alphanumeric and 6-12 characters long */
int isValidRoll(const char *roll)
{
    size_t len = strlen(roll), i;
    if (len < 6 || len > 12)
        return 0;
    for (i = 0; i < len; i++)
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    return 1;
}

/* Case-insensitive comparison (used for duplicates and sorting) */
int ciCompare(const char *a, const char *b)
{
    while (*a && *b) {
        int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (d != 0)
            return d;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int findRoll(Seat *arr, int n, const char *roll)
{
    int i;
    for (i = 0; i < n; i++)
        if (ciCompare(arr[i].rollNumber, roll) == 0)
            return i;
    return -1;
}

/* 9 + 4. Sort by roll number, then generate H<hall>-S<seat> codes */
void assignSeats(Seat *arr, int n, int capacity)
{
    int i, j;
    for (i = 1; i < n; i++) {              /* insertion sort */
        Seat key = arr[i];
        j = i - 1;
        while (j >= 0 && ciCompare(arr[j].rollNumber, key.rollNumber) > 0) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    for (i = 0; i < n; i++) {
        arr[i].hallNumber = i / capacity + 1;
        snprintf(arr[i].seatNumber, sizeof arr[i].seatNumber, "H%d-S%02d",
                 arr[i].hallNumber, i % capacity + 1);
    }
}

/* 10. Display grouped by hall */
void displayPlan(Seat *arr, int n, int capacity)
{
    int hall, i, halls = (n + capacity - 1) / capacity;
    if (n == 0) {
        printf("No students registered.\n");
        return;
    }
    for (hall = 1; hall <= halls; hall++) {
        printf("\n--- Hall %d ---\n", hall);
        printf("%-8s %-14s %s\n", "Seat", "Roll Number", "Name");
        for (i = 0; i < n; i++)
            if (arr[i].hallNumber == hall)
                printf("%-8s %-14s %s\n", arr[i].seatNumber, arr[i].rollNumber,
                       arr[i].studentName);
    }
}

int main(void)
{
    int capacity, n = 0, choice, i;
    Seat *arr;

    do {
        printf("Seats per hall: ");
        scanf("%d", &capacity);
    } while (capacity < 1);

    /* 1. Dynamically allocate the array of Seat structures */
    arr = malloc(sizeof(Seat));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    do {
        printf("\n===== EXAM SEATING MENU =====\n");
        printf("1. Add student\n2. Remove student\n3. Search by roll number\n");
        printf("4. Display seating plan\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[100], roll[100];
            printf("Student name: ");
            scanf(" %99[^\n]", name);
            printf("Roll number : ");
            scanf(" %99s", roll);

            if (!isValidRoll(roll)) {
                printf("Rejected: roll number must be 6-12 alphanumeric characters.\n");
            } else if (findRoll(arr, n, roll) != -1) {
                printf("Rejected: duplicate roll number.\n");
            } else {
                /* 5. grow the array with realloc() */
                Seat *tmp = realloc(arr, (size_t)(n + 1) * sizeof(Seat));
                if (tmp == NULL) {
                    printf("Memory allocation failed.\n");
                } else {
                    arr = tmp;
                    /* 3. exact-length allocation for the name */
                    arr[n].studentName = malloc(strlen(name) + 1);
                    if (arr[n].studentName == NULL) {
                        printf("Memory allocation failed.\n");
                    } else {
                        strcpy(arr[n].studentName, name);
                        strcpy(arr[n].rollNumber, roll);
                        arr[n].seatNumber[0] = '\0';
                        arr[n].hallNumber = 0;
                        n++;
                        assignSeats(arr, n, capacity);
                        printf("Student added.\n");
                    }
                }
            }
        } else if (choice == 2) {
            char roll[100];
            int idx;
            printf("Roll number to remove: ");
            scanf(" %99s", roll);
            idx = findRoll(arr, n, roll);
            if (idx == -1) {
                printf("Student not found.\n");
            } else {
                free(arr[idx].studentName);               /* free the name   */
                for (i = idx; i < n - 1; i++)             /* shift left      */
                    arr[i] = arr[i + 1];
                n--;
                {
                    Seat *tmp = realloc(arr, (size_t)(n > 0 ? n : 1) * sizeof(Seat));
                    if (tmp != NULL)
                        arr = tmp;                        /* shrink          */
                }
                assignSeats(arr, n, capacity);            /* re-generate     */
                printf("Student removed and seats re-generated.\n");
            }
        } else if (choice == 3) {
            char roll[100];
            int idx;
            printf("Roll number to search: ");
            scanf(" %99s", roll);
            idx = findRoll(arr, n, roll);
            if (idx == -1)
                printf("Student not found.\n");
            else
                printf("%s (%s) -> Seat %s, Hall %d\n", arr[idx].studentName,
                       arr[idx].rollNumber, arr[idx].seatNumber, arr[idx].hallNumber);
        } else if (choice == 4) {
            displayPlan(arr, n, capacity);
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    /* 11. Free every studentName, then the array itself */
    for (i = 0; i < n; i++)
        free(arr[i].studentName);
    free(arr);

    return 0;
}
