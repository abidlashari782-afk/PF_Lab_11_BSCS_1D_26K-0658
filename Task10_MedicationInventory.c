/* Lab 11 - Task 10: Medication Inventory Manager (DMA + nested structure) */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    int month;   /* 1-12 */
    int year;
} Date;

typedef struct {
    char  medicineName[40];
    int   quantityAvailable;
    float unitPrice;
    int   reorderLevel;
    Date  expiry;
} Medicine;

/* Case-insensitive comparison (used for duplicates and searching) */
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

int findMedicine(Medicine *arr, int n, const char *name)
{
    int i;
    for (i = 0; i < n; i++)
        if (ciCompare(arr[i].medicineName, name) == 0)
            return i;
    return -1;
}

void printMedicine(const Medicine *m)
{
    printf("%-20s qty: %-5d price: Rs. %-8.2f reorder at: %-4d expiry: %02d/%d\n",
           m->medicineName, m->quantityAvailable, m->unitPrice, m->reorderLevel,
           m->expiry.month, m->expiry.year);
}

void printInventory(Medicine *arr, int n)
{
    int i;
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    printf("\n----------------------- INVENTORY -----------------------\n");
    for (i = 0; i < n; i++)
        printMedicine(&arr[i]);
    printf("---------------------------------------------------------\n");
}

float inventoryValue(Medicine *arr, int n)
{
    int i;
    float total = 0.0f;
    for (i = 0; i < n; i++)
        total += arr[i].quantityAvailable * arr[i].unitPrice;
    return total;
}

/* Asks for a name and returns its index (or -1 with a message) */
int askMedicine(Medicine *arr, int n)
{
    char name[100];
    int idx;
    printf("Medicine name: ");
    scanf(" %99[^\n]", name);
    idx = findMedicine(arr, n, name);
    if (idx == -1)
        printf("Medicine not found.\n");
    return idx;
}

int main(void)
{
    Medicine *meds = NULL;
    int n = 0, choice, i;

    do {
        printf("\n===== PHARMACY MENU =====\n");
        printf(" 1. Add medicine           2. Remove medicine\n");
        printf(" 3. Sell                   4. Restock\n");
        printf(" 5. Search by name         6. Low-stock alerts\n");
        printf(" 7. Expiry report          8. Total inventory value\n");
        printf(" 9. Highest stock value   10. Display inventory\n");
        printf(" 0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Medicine m;
            printf("Medicine name: ");
            scanf(" %39[^\n]", m.medicineName);
            if (findMedicine(meds, n, m.medicineName) != -1) {
                /* 6. no duplicate names (case-insensitive) */
                printf("Rejected: this medicine already exists.\n");
            } else {
                printf("Quantity available: ");
                scanf("%d", &m.quantityAvailable);
                printf("Unit price: ");
                scanf("%f", &m.unitPrice);
                printf("Reorder level: ");
                scanf("%d", &m.reorderLevel);
                do {
                    printf("Expiry (month year): ");
                    scanf("%d %d", &m.expiry.month, &m.expiry.year);
                } while (m.expiry.month < 1 || m.expiry.month > 12 || m.expiry.year < 1);

                if (m.quantityAvailable < 0 || m.unitPrice < 0 || m.reorderLevel < 0) {
                    printf("Rejected: values cannot be negative.\n");
                } else {
                    /* 2. grow the array with realloc() */
                    Medicine *tmp = realloc(meds, (size_t)(n + 1) * sizeof(Medicine));
                    if (tmp == NULL) {
                        printf("Memory allocation failed.\n");
                    } else {
                        meds = tmp;
                        meds[n++] = m;
                        printf("Medicine added.\n");
                    }
                }
            }
        } else if (choice == 2) {
            /* 3. shift remaining records left and shrink with realloc() */
            int idx = askMedicine(meds, n);
            if (idx >= 0) {
                for (i = idx; i < n - 1; i++)
                    meds[i] = meds[i + 1];
                n--;
                if (n == 0) {
                    free(meds);
                    meds = NULL;
                } else {
                    Medicine *tmp = realloc(meds, (size_t)n * sizeof(Medicine));
                    if (tmp != NULL)
                        meds = tmp;
                }
                printf("Medicine removed.\n");
            }
        } else if (choice == 3) {
            /* 7. Sell: reject sales larger than the stock, show the bill */
            int idx = askMedicine(meds, n);
            if (idx >= 0) {
                int qty;
                printf("Quantity to sell: ");
                scanf("%d", &qty);
                if (qty < 1) {
                    printf("Rejected: quantity must be at least 1.\n");
                } else if (qty > meds[idx].quantityAvailable) {
                    printf("Rejected: only %d unit(s) in stock.\n",
                           meds[idx].quantityAvailable);
                } else {
                    meds[idx].quantityAvailable -= qty;
                    printf("Sold %d x %s. Bill amount: Rs. %.2f\n", qty,
                           meds[idx].medicineName, qty * meds[idx].unitPrice);
                }
            }
        } else if (choice == 4) {
            /* 8. Restock an existing medicine */
            int idx = askMedicine(meds, n);
            if (idx >= 0) {
                int qty;
                printf("Quantity to add: ");
                scanf("%d", &qty);
                if (qty < 1) {
                    printf("Rejected: quantity must be at least 1.\n");
                } else {
                    meds[idx].quantityAvailable += qty;
                    printf("Restocked. New quantity of %s: %d\n", meds[idx].medicineName,
                           meds[idx].quantityAvailable);
                }
            }
        } else if (choice == 5) {
            /* 11. Search by name */
            int idx = askMedicine(meds, n);
            if (idx >= 0)
                printMedicine(&meds[idx]);
        } else if (choice == 6) {
            /* 5. Low-stock alerts */
            int any = 0;
            for (i = 0; i < n; i++)
                if (meds[i].quantityAvailable < meds[i].reorderLevel) {
                    printf("LOW STOCK: %s has %d (reorder level %d)\n",
                           meds[i].medicineName, meds[i].quantityAvailable,
                           meds[i].reorderLevel);
                    any = 1;
                }
            if (!any)
                printf("No medicines are below their reorder level.\n");
        } else if (choice == 7) {
            /* 9. Expired and expiring within the next 3 months */
            Date now;
            int anyExpired = 0, anySoon = 0;
            do {
                printf("Current month and year (month year): ");
                scanf("%d %d", &now.month, &now.year);
            } while (now.month < 1 || now.month > 12 || now.year < 1);

            printf("\nExpired medicines:\n");
            for (i = 0; i < n; i++) {
                int diff = (meds[i].expiry.year - now.year) * 12 +
                           (meds[i].expiry.month - now.month);
                if (diff < 0) {
                    printf("  %s (expired %02d/%d)\n", meds[i].medicineName,
                           meds[i].expiry.month, meds[i].expiry.year);
                    anyExpired = 1;
                }
            }
            if (!anyExpired)
                printf("  None\n");

            printf("Expiring within the next 3 months:\n");
            for (i = 0; i < n; i++) {
                int diff = (meds[i].expiry.year - now.year) * 12 +
                           (meds[i].expiry.month - now.month);
                if (diff >= 0 && diff <= 3) {
                    printf("  %s (expires %02d/%d)\n", meds[i].medicineName,
                           meds[i].expiry.month, meds[i].expiry.year);
                    anySoon = 1;
                }
            }
            if (!anySoon)
                printf("  None\n");
        } else if (choice == 8) {
            /* 4. Total inventory value */
            printf("Total inventory value: Rs. %.2f\n", inventoryValue(meds, n));
        } else if (choice == 9) {
            /* 10. Medicine with the highest stock value */
            if (n == 0) {
                printf("Inventory is empty.\n");
            } else {
                int best = 0;
                for (i = 1; i < n; i++)
                    if (meds[i].quantityAvailable * meds[i].unitPrice >
                        meds[best].quantityAvailable * meds[best].unitPrice)
                        best = i;
                printf("Highest stock value: %s (Rs. %.2f)\n", meds[best].medicineName,
                       meds[best].quantityAvailable * meds[best].unitPrice);
            }
        } else if (choice == 10) {
            printInventory(meds, n);
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    /* 12. Display the complete inventory before exiting */
    printInventory(meds, n);
    free(meds);
    return 0;
}
