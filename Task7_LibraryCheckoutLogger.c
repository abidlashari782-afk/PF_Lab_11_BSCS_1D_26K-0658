/* Lab 11 - Task 7: Digital Library Checkout Logger (DMA + nested structure) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS_PER_MEMBER 3
#define FINE_PER_DAY 20

/* 1. Nested structure */
typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int  returnDueDays;
    Date dueDate;
} Checkout;

/* 4. Leap year: divisible by 4 and not by 100, or divisible by 400 */
int isLeap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year)
{
    static const int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && isLeap(year))
        return 29;
    return days[month - 1];
}

int validDate(Date d)
{
    return d.year >= 1 && d.month >= 1 && d.month <= 12 && d.day >= 1 &&
           d.day <= daysInMonth(d.month, d.year);
}

/* 3. Adds returnDueDays to the checkout date, moving to the next month/year */
void calculateDueDate(Checkout *c)
{
    Date d = c->checkoutTime;
    int i;
    for (i = 0; i < c->returnDueDays; i++) {
        d.day++;
        if (d.day > daysInMonth(d.month, d.year)) {
            d.day = 1;
            d.month++;
            if (d.month > 12) {
                d.month = 1;
                d.year++;
            }
        }
    }
    c->dueDate = d;
}

/* Converts a date to a day count so two dates can be subtracted */
long dateToDays(Date d)
{
    long total = 0;
    int y, m;
    for (y = 1; y < d.year; y++)
        total += isLeap(y) ? 366 : 365;
    for (m = 1; m < d.month; m++)
        total += daysInMonth(m, d.year);
    return total + d.day;
}

int booksOfMember(Checkout *arr, int n, const char *id)
{
    int i, count = 0;
    for (i = 0; i < n; i++)
        if (strcmp(arr[i].memberID, id) == 0)
            count++;
    return count;
}

Date readDate(const char *label)
{
    Date d = { 0, 0, 0 };
    do {
        printf("%s (day month year): ", label);
        if (scanf("%d %d %d", &d.day, &d.month, &d.year) != 3) {
            int ch;
            d.day = d.month = d.year = 0;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;                                  /* discard bad input */
            if (ch == EOF)
                exit(1);
        }
        if (!validDate(d))
            printf("Invalid date, try again.\n");
    } while (!validDate(d));
    return d;
}

/* 9. Table of all records with due dates */
void printTable(Checkout *arr, int n)
{
    int i;
    if (n == 0) {
        printf("No checkout records.\n");
        return;
    }
    printf("\n%-4s %-25s %-10s %-12s %-5s %-12s\n", "No.", "Book", "Member",
           "Checkout", "Days", "Due Date");
    printf("-------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-4d %-25s %-10s %02d/%02d/%04d   %-5d %02d/%02d/%04d\n", i + 1,
               arr[i].bookTitle, arr[i].memberID, arr[i].checkoutTime.day,
               arr[i].checkoutTime.month, arr[i].checkoutTime.year,
               arr[i].returnDueDays, arr[i].dueDate.day, arr[i].dueDate.month,
               arr[i].dueDate.year);
}

int main(void)
{
    Checkout *records = NULL;
    int n = 0, choice, i, j;

    do {
        printf("\n===== LIBRARY MENU =====\n");
        printf("1. Check out a book\n2. Return a book\n3. Overdue books and fines\n");
        printf("4. Books checked out per member\n5. Show all records\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Checkout c;
            printf("Book title: ");
            scanf(" %59[^\n]", c.bookTitle);
            printf("Member ID : ");
            scanf(" %9s", c.memberID);

            /* 5. Maximum of three books per member */
            if (booksOfMember(records, n, c.memberID) >= MAX_BOOKS_PER_MEMBER) {
                printf("Error: member %s already has %d books checked out.\n",
                       c.memberID, MAX_BOOKS_PER_MEMBER);
            } else {
                c.checkoutTime = readDate("Checkout date");
                do {
                    printf("Return period in days (1 or more): ");
                    scanf("%d", &c.returnDueDays);
                } while (c.returnDueDays < 1);
                calculateDueDate(&c);

                /* 2. Expand the dynamic array with realloc() */
                Checkout *tmp = realloc(records, (size_t)(n + 1) * sizeof(Checkout));
                if (tmp == NULL) {
                    printf("Memory allocation failed.\n");
                } else {
                    records = tmp;
                    records[n++] = c;
                    printf("Checked out. Due date: %02d/%02d/%04d\n", c.dueDate.day,
                           c.dueDate.month, c.dueDate.year);
                }
            }
        } else if (choice == 2) {
            /* 6. Remove the record by shifting and shrinking with realloc() */
            char title[60], id[10];
            int found = -1;
            printf("Book title: ");
            scanf(" %59[^\n]", title);
            printf("Member ID : ");
            scanf(" %9s", id);
            for (i = 0; i < n; i++)
                if (strcmp(records[i].bookTitle, title) == 0 &&
                    strcmp(records[i].memberID, id) == 0) {
                    found = i;
                    break;
                }
            if (found == -1) {
                printf("No such checkout record.\n");
            } else {
                for (j = found; j < n - 1; j++)
                    records[j] = records[j + 1];
                n--;
                if (n == 0) {
                    free(records);
                    records = NULL;
                } else {
                    Checkout *tmp = realloc(records, (size_t)n * sizeof(Checkout));
                    if (tmp != NULL)
                        records = tmp;
                }
                printf("Book returned.\n");
            }
        } else if (choice == 3) {
            /* 7. Today's date, overdue list and Rs. 20 per day fine */
            Date today = readDate("Today's date");
            int any = 0;
            long totalFine = 0;
            for (i = 0; i < n; i++) {
                long late = dateToDays(today) - dateToDays(records[i].dueDate);
                if (late > 0) {
                    printf("OVERDUE: \"%s\" (member %s), due %02d/%02d/%04d, %ld day(s) late, fine Rs. %ld\n",
                           records[i].bookTitle, records[i].memberID,
                           records[i].dueDate.day, records[i].dueDate.month,
                           records[i].dueDate.year, late, late * FINE_PER_DAY);
                    totalFine += late * FINE_PER_DAY;
                    any = 1;
                }
            }
            if (!any)
                printf("No overdue books.\n");
            else
                printf("Total fines: Rs. %ld\n", totalFine);
        } else if (choice == 4) {
            /* 8. Books currently checked out by each member */
            int any = 0;
            for (i = 0; i < n; i++) {
                int seenBefore = 0;
                for (j = 0; j < i; j++)
                    if (strcmp(records[i].memberID, records[j].memberID) == 0)
                        seenBefore = 1;
                if (!seenBefore) {
                    printf("Member %s : %d book(s)\n", records[i].memberID,
                           booksOfMember(records, n, records[i].memberID));
                    any = 1;
                }
            }
            if (!any)
                printf("No books are checked out.\n");
        } else if (choice == 5) {
            printTable(records, n);
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    free(records);
    return 0;
}
