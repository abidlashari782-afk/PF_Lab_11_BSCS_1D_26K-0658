/* Lab 11 - Task 6: Temperature Monitoring and Alert System (DMA) */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int   hour;         /* 0-23 */
    int   minute;       /* 0-59 */
    float temperature;  /* degrees C */
} Reading;

int minutesOfDay(const Reading *r)
{
    return r->hour * 60 + r->minute;
}

/* Reads one reading. 4. Rejects invalid times and times earlier than the
   previous reading. Returns 1 if accepted, 0 if rejected. */
int readReading(Reading *r, const Reading *previous)
{
    printf("  Hour (0-23): ");
    scanf("%d", &r->hour);
    printf("  Minute (0-59): ");
    scanf("%d", &r->minute);
    printf("  Temperature (C): ");
    scanf("%f", &r->temperature);

    if (r->hour < 0 || r->hour > 23 || r->minute < 0 || r->minute > 59) {
        printf("Rejected: invalid time.\n");
        return 0;
    }
    if (previous != NULL && minutesOfDay(r) < minutesOfDay(previous)) {
        printf("Rejected: time is earlier than the previous reading (%02d:%02d).\n",
               previous->hour, previous->minute);
        return 0;
    }
    return 1;
}

void printSummary(Reading *a, int n, float high, float low)
{
    int i, hi = 0, lo = 0, above = 0, below = 0;
    float sum = 0.0f;

    if (n == 0) {
        printf("No readings recorded.\n");
        return;
    }

    printf("\n================ SUMMARY REPORT ================\n");
    printf("%-4s %-8s %s\n", "No.", "Time", "Temp (C)");
    for (i = 0; i < n; i++)
        printf("%-4d %02d:%02d    %.1f\n", i + 1, a[i].hour, a[i].minute,
               a[i].temperature);

    for (i = 0; i < n; i++) {
        if (a[i].temperature > a[hi].temperature) hi = i;
        if (a[i].temperature < a[lo].temperature) lo = i;
        if (a[i].temperature > high) above++;
        if (a[i].temperature < low)  below++;
        sum += a[i].temperature;
    }

    printf("\nHighest : %.1f C at %02d:%02d\n", a[hi].temperature, a[hi].hour, a[hi].minute);
    printf("Lowest  : %.1f C at %02d:%02d\n", a[lo].temperature, a[lo].hour, a[lo].minute);
    printf("Readings above high threshold (%.1f): %d\n", high, above);
    printf("Readings below low threshold (%.1f) : %d\n", low, below);
    printf("Average temperature: %.2f C\n", sum / n);
    printf("Temperature range  : %.1f C\n", a[hi].temperature - a[lo].temperature);

    /* 6. Sudden changes of more than 5 C between consecutive readings */
    printf("\nSudden changes (> 5 C):\n");
    {
        int found = 0;
        for (i = 1; i < n; i++) {
            float diff = a[i].temperature - a[i - 1].temperature;
            if (fabsf(diff) > 5.0f) {
                printf("  %02d:%02d -> %02d:%02d : %.1f C -> %.1f C (change %+.1f C)\n",
                       a[i - 1].hour, a[i - 1].minute, a[i].hour, a[i].minute,
                       a[i - 1].temperature, a[i].temperature, diff);
                found = 1;
            }
        }
        if (!found)
            printf("  None\n");
    }

    /* 7. Longest continuous alert period (consecutive readings above high) */
    {
        int bestStart = -1, bestLen = 0, curStart = 0, curLen = 0;
        for (i = 0; i < n; i++) {
            if (a[i].temperature > high) {
                if (curLen == 0)
                    curStart = i;
                curLen++;
                if (curLen > bestLen) {
                    bestLen = curLen;
                    bestStart = curStart;
                }
            } else {
                curLen = 0;
            }
        }
        printf("\nLongest continuous alert period: ");
        if (bestLen == 0)
            printf("none\n");
        else
            printf("%d reading(s), from %02d:%02d to %02d:%02d\n", bestLen,
                   a[bestStart].hour, a[bestStart].minute,
                   a[bestStart + bestLen - 1].hour, a[bestStart + bestLen - 1].minute);
    }
    printf("================================================\n");
}

int main(void)
{
    Reading *readings;
    int n = 0, i, choice;
    float highThreshold, lowThreshold;

    printf("High alert threshold (C): ");
    scanf("%f", &highThreshold);
    printf("Low alert threshold (C): ");
    scanf("%f", &lowThreshold);

    /* 1. Initial readings stored with malloc() */
    do {
        printf("How many initial readings (at least 1)? ");
        scanf("%d", &n);
    } while (n < 1);

    readings = malloc((size_t)n * sizeof(Reading));
    if (readings == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    {
        int total = n;
        n = 0;
        while (n < total) {
            printf("Reading %d:\n", n + 1);
            if (readReading(&readings[n], n > 0 ? &readings[n - 1] : NULL))
                n++;
        }
    }

    do {
        printf("\n===== TEMPERATURE MENU =====\n");
        printf("1. Append a reading\n2. Delete a reading\n3. Summary report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            /* 2. Append with realloc() */
            Reading *tmp = realloc(readings, (size_t)(n + 1) * sizeof(Reading));
            if (tmp == NULL) {
                printf("Memory allocation failed.\n");
            } else {
                readings = tmp;
                printf("New reading:\n");
                if (readReading(&readings[n], n > 0 ? &readings[n - 1] : NULL)) {
                    n++;
                    printf("Reading added.\n");
                } else {
                    /* rejected: shrink back to the previous size */
                    tmp = realloc(readings, (size_t)(n > 0 ? n : 1) * sizeof(Reading));
                    if (tmp != NULL)
                        readings = tmp;
                }
            }
        } else if (choice == 2) {
            /* 8. Delete an incorrect reading and shrink with realloc() */
            int idx;
            if (n == 0) {
                printf("No readings to delete.\n");
            } else {
                printf("Reading number to delete (1-%d): ", n);
                scanf("%d", &idx);
                if (idx < 1 || idx > n) {
                    printf("Invalid reading number.\n");
                } else {
                    Reading *tmp;
                    for (i = idx - 1; i < n - 1; i++)
                        readings[i] = readings[i + 1];
                    n--;
                    tmp = realloc(readings, (size_t)(n > 0 ? n : 1) * sizeof(Reading));
                    if (tmp != NULL)
                        readings = tmp;
                    printf("Reading deleted.\n");
                }
            }
        } else if (choice == 3) {
            printSummary(readings, n, highThreshold, lowThreshold);
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    /* 9. Final summary of all readings and results */
    printSummary(readings, n, highThreshold, lowThreshold);

    free(readings);
    return 0;
}
