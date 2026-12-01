/* Lab 11 - Task 8: Car Rental Duration and Cost Calculator (DMA) */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define SALES_TAX 0.16f

typedef struct {
    char  customerName[50];
    char  carType;     /* E = Economy, S = Sedan, L = Luxury */
    int   duration;    /* entered by the user */
    char  unit;        /* H = hours, D = days */
    float totalCost;   /* final amount payable */
} Rental;

/* Index 0 = Economy, 1 = Sedan, 2 = Luxury */
const char *typeNames[3]   = { "Economy", "Sedan", "Luxury" };
const float hourlyRate[3]  = { 500.0f, 800.0f, 1500.0f };
const float dailyRate[3]   = { 8000.0f, 12000.0f, 25000.0f };
int fleet[3]               = { 3, 2, 1 };   /* 8. fixed fleet per car type */

int typeIndex(char t)
{
    switch (t) {
        case 'E': return 0;
        case 'S': return 1;
        default:  return 2;
    }
}

/* 2. Convert every duration to hours (1 day = 24 hours) */
int toHours(const Rental *r)
{
    return (r->unit == 'D') ? r->duration * 24 : r->duration;
}

/* Works out the bill from the rental data.
   4-6. different rates, discount (>7 days 10%, >3 days 5%), then 16% tax */
float computeBill(const Rental *r, float *rate, float *discountPct,
                  float *discountAmt, float *taxAmt)
{
    int   t = typeIndex(r->carType);
    int   hours = toHours(r);
    float base, afterDiscount;

    if (r->unit == 'D') {
        *rate = dailyRate[t];
        base = r->duration * dailyRate[t];
    } else {
        *rate = hourlyRate[t];
        base = r->duration * hourlyRate[t];
    }

    if (hours > 7 * 24)
        *discountPct = 10.0f;
    else if (hours > 3 * 24)
        *discountPct = 5.0f;
    else
        *discountPct = 0.0f;

    *discountAmt = base * (*discountPct / 100.0f);
    afterDiscount = base - *discountAmt;
    *taxAmt = afterDiscount * SALES_TAX;      /* tax is added after discount */
    return afterDiscount + *taxAmt;
}

void printInvoice(const Rental *r)
{
    float rate, discPct, discAmt, tax;
    float total = computeBill(r, &rate, &discPct, &discAmt, &tax);
    printf("\n------------------ INVOICE ------------------\n");
    printf("Customer : %s\n", r->customerName);
    printf("Car type : %s\n", typeNames[typeIndex(r->carType)]);
    printf("Duration : %d %s (%d hours)\n", r->duration,
           r->unit == 'D' ? "day(s)" : "hour(s)", toHours(r));
    printf("Rate     : Rs. %.2f per %s\n", rate, r->unit == 'D' ? "day" : "hour");
    printf("Discount : %.0f%% (Rs. %.2f)\n", discPct, discAmt);
    printf("Sales tax: 16%% (Rs. %.2f)\n", tax);
    printf("TOTAL    : Rs. %.2f\n", total);
    printf("---------------------------------------------\n");
}

int main(void)
{
    Rental *rentals = NULL;     /* 1. start with an empty array */
    int n = 0, i;
    char again = 'y';

    printf("Fleet available: Economy %d, Sedan %d, Luxury %d\n", fleet[0], fleet[1], fleet[2]);
    printf("Rates: Economy Rs.500/h Rs.8000/d | Sedan Rs.800/h Rs.12000/d | Luxury Rs.1500/h Rs.25000/d\n");

    while (again == 'y' || again == 'Y') {
        Rental r;
        int t;

        printf("\nCustomer name: ");
        scanf(" %49[^\n]", r.customerName);
        do {
            printf("Car type (E = Economy, S = Sedan, L = Luxury): ");
            scanf(" %c", &r.carType);
            r.carType = (char)toupper((unsigned char)r.carType);
        } while (r.carType != 'E' && r.carType != 'S' && r.carType != 'L');

        t = typeIndex(r.carType);
        if (fleet[t] == 0) {
            printf("Sorry, no %s car is available. Rental rejected.\n", typeNames[t]);
        } else {
            do {
                printf("Rental unit (H = hours, D = days): ");
                scanf(" %c", &r.unit);
                r.unit = (char)toupper((unsigned char)r.unit);
            } while (r.unit != 'H' && r.unit != 'D');
            do {
                printf("Duration (1 or more): ");
                scanf("%d", &r.duration);
            } while (r.duration < 1);

            {
                float rate, dp, da, tx;
                r.totalCost = computeBill(&r, &rate, &dp, &da, &tx);
            }

            /* grow the array every time a new car is rented */
            Rental *tmp = realloc(rentals, (size_t)(n + 1) * sizeof(Rental));
            if (tmp == NULL) {
                printf("Memory allocation failed.\n");
            } else {
                rentals = tmp;
                rentals[n++] = r;
                fleet[t]--;
                printf("Rental recorded. Total payable: Rs. %.2f (%d %s car(s) left)\n",
                       r.totalCost, fleet[t], typeNames[t]);
            }
        }

        printf("Rent another car? (y/n): ");
        scanf(" %c", &again);
    }

    if (n == 0) {
        printf("\nNo rentals today.\n");
        free(rentals);
        return 0;
    }

    /* 3. Pointer-based calculations */
    {
        Rental *p, *longest = rentals;
        long totalHours = 0;
        float totalRevenue = 0.0f, revenueByType[3] = { 0, 0, 0 };

        for (p = rentals; p < rentals + n; p++) {
            totalHours += toHours(p);
            totalRevenue += p->totalCost;
            revenueByType[typeIndex(p->carType)] += p->totalCost;
            if (toHours(p) > toHours(longest))
                longest = p;
        }

        printf("\n=========== END OF DAY SUMMARY ===========\n");
        printf("Total rental time : %ld hours\n", totalHours);
        printf("Longest rental    : %s (%d hours)\n", longest->customerName, toHours(longest));
        printf("\nCost per customer:\n");
        for (p = rentals; p < rentals + n; p++)
            printf("  %-20s Rs. %.2f\n", p->customerName, p->totalCost);

        /* 7. Totals */
        printf("\nTotal revenue     : Rs. %.2f\n", totalRevenue);
        printf("Average duration  : %.2f hours\n", (float)totalHours / n);
        printf("Revenue by car type:\n");
        for (i = 0; i < 3; i++)
            printf("  %-8s Rs. %.2f\n", typeNames[i], revenueByType[i]);
        printf("==========================================\n");

        /* 9. Invoice for each customer */
        for (p = rentals; p < rentals + n; p++)
            printInvoice(p);
    }

    free(rentals);
    return 0;
}
