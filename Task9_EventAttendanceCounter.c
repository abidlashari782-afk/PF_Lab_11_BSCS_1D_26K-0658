/* Lab 11 - Task 9: Real-Time Event Attendance Counter (DMA) */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;   /* total people who entered through this gate */
    int exits;     /* total people who left through this gate    */
    int isOpen;    /* 1 = open, 0 = closed */
} Gate;

int totalEntries(Gate *g, int n)
{
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += g[i].entries;
    return sum;
}

int totalExits(Gate *g, int n)
{
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += g[i].exits;
    return sum;
}

int findGate(Gate *g, int n)
{
    int id, i;
    printf("Gate ID: ");
    scanf("%d", &id);
    for (i = 0; i < n; i++)
        if (g[i].gateID == id)
            return i;
    printf("No such gate.\n");
    return -1;
}

/* qsort comparator: highest attendance (entries) first */
int byAttendanceDesc(const void *a, const void *b)
{
    const Gate *x = a, *y = b;
    return y->entries - x->entries;
}

/* 12. Attendance at each gate, with share and sorted order */
void report(Gate *g, int n, int capacity)
{
    int i, entries = totalEntries(g, n), exits = totalExits(g, n);
    int inside = entries - exits, best = 0;
    Gate *sorted;

    printf("\n================ ATTENDANCE REPORT ================\n");
    printf("Total attendees (entries) : %d\n", entries);
    printf("Total exits               : %d\n", exits);
    printf("Currently inside          : %d / %d\n", inside, capacity);

    for (i = 1; i < n; i++)
        if (g[i].entries > g[best].entries)
            best = i;
    printf("Gate with highest attendance: Gate %d (%d entries)\n", g[best].gateID,
           g[best].entries);

    /* 9. Each gate's share of total attendance */
    printf("\n%-6s %-8s %-8s %-8s %-8s\n", "Gate", "Entries", "Exits", "Share", "Status");
    for (i = 0; i < n; i++)
        printf("%-6d %-8d %-8d %6.1f%%  %-8s\n", g[i].gateID, g[i].entries, g[i].exits,
               entries > 0 ? 100.0f * g[i].entries / entries : 0.0f,
               g[i].isOpen ? "Open" : "Closed");

    /* 11. Gates sorted from highest to lowest attendance (sorted copy) */
    sorted = malloc((size_t)n * sizeof(Gate));
    if (sorted != NULL) {
        for (i = 0; i < n; i++)
            sorted[i] = g[i];
        qsort(sorted, (size_t)n, sizeof(Gate), byAttendanceDesc);
        printf("\nGates by attendance (highest to lowest):\n");
        for (i = 0; i < n; i++)
            printf("  %d. Gate %d - %d entries\n", i + 1, sorted[i].gateID,
                   sorted[i].entries);
        free(sorted);
    }
    printf("===================================================\n");
}

int main(void)
{
    Gate *gates;
    int n, capacity, choice, i;

    do {
        printf("Maximum safe capacity of the venue: ");
        scanf("%d", &capacity);
    } while (capacity < 1);

    do {
        printf("Number of initial gates (1 or more): ");
        scanf("%d", &n);
    } while (n < 1);

    /* 1. Dynamically allocate the initial gates */
    gates = malloc((size_t)n * sizeof(Gate));
    if (gates == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do {
        int inside = totalEntries(gates, n) - totalExits(gates, n);

        printf("\n===== EVENT MENU (inside: %d / %d) =====\n", inside, capacity);
        printf("1. Record entries\n2. Record exits\n3. Add a gate\n");
        printf("4. Close a gate\n5. Report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int k = findGate(gates, n);
            if (k >= 0) {
                int people;
                printf("Number of people entering: ");
                scanf("%d", &people);
                if (people < 1) {
                    printf("Rejected: enter a positive number.\n");
                } else if (!gates[k].isOpen) {
                    printf("Rejected: Gate %d is closed and cannot record entries.\n",
                           gates[k].gateID);
                } else if (inside + people > capacity) {
                    /* 6. never exceed the maximum capacity */
                    printf("Rejected: this would exceed the maximum capacity of %d.\n",
                           capacity);
                } else {
                    gates[k].entries += people;
                    inside += people;
                    printf("Recorded %d entries at Gate %d.\n", people, gates[k].gateID);
                    /* 7. warning at 90% of capacity */
                    if (inside * 10 >= capacity * 9)
                        printf("WARNING: venue has reached 90%% of its capacity (%d / %d)!\n",
                               inside, capacity);
                }
            }
        } else if (choice == 2) {
            int k = findGate(gates, n);
            if (k >= 0) {
                int people;
                printf("Number of people leaving: ");
                scanf("%d", &people);
                if (people < 1) {
                    printf("Rejected: enter a positive number.\n");
                } else if (people > inside) {
                    /* 8. cannot exit more people than are inside */
                    printf("Rejected: only %d people are inside.\n", inside);
                } else {
                    gates[k].exits += people;
                    printf("Recorded %d exits at Gate %d.\n", people, gates[k].gateID);
                }
            }
        } else if (choice == 3) {
            /* 2. Add more gates using realloc() */
            Gate *tmp = realloc(gates, (size_t)(n + 1) * sizeof(Gate));
            if (tmp == NULL) {
                printf("Memory allocation failed.\n");
            } else {
                gates = tmp;
                gates[n].gateID = gates[n - 1].gateID + 1;
                gates[n].entries = 0;
                gates[n].exits = 0;
                gates[n].isOpen = 1;
                printf("Gate %d added.\n", gates[n].gateID);
                n++;
            }
        } else if (choice == 4) {
            /* 10. A closed gate still appears in reports */
            int k = findGate(gates, n);
            if (k >= 0) {
                gates[k].isOpen = 0;
                printf("Gate %d closed.\n", gates[k].gateID);
            }
        } else if (choice == 5) {
            report(gates, n, capacity);
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    report(gates, n, capacity);
    free(gates);
    return 0;
}
