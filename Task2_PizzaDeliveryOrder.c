/* Lab 11 - Task 2: Pizza Delivery Order (Nested Structure) */
#include <stdio.h>
#include <ctype.h>

typedef struct {
    char street[40];
    char city[30];
    char postalCode[10];
} Address;

typedef struct {
    int hour;
    int minute;
    int second;
} TimeStamp;

struct PizzaOrder {
    int       orderID;
    char      customerName[30];
    Address   address;       /* nested */
    TimeStamp orderTime;     /* nested */
    TimeStamp deliveryTime;  /* nested */
    char      pizzaSize;     /* 'S', 'M' or 'L' */
    float     price;
};

/* Swaps all members of two orders using a temporary variable */
void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

/* Side-by-side table using nested dot access */
void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    printf("\n%-14s | %-22s | %-22s\n", "Field", "Order A", "Order B");
    printf("---------------+------------------------+-----------------------\n");
    printf("%-14s | %-22d | %-22d\n", "Order ID", a->orderID, b->orderID);
    printf("%-14s | %-22s | %-22s\n", "Customer", a->customerName, b->customerName);
    printf("%-14s | %-22s | %-22s\n", "Street", a->address.street, b->address.street);
    printf("%-14s | %-22s | %-22s\n", "City", a->address.city, b->address.city);
    printf("%-14s | %-22s | %-22s\n", "Postal code", a->address.postalCode, b->address.postalCode);
    {
        char ta[16], tb[16];
        snprintf(ta, sizeof ta, "%02d:%02d:%02d", a->orderTime.hour, a->orderTime.minute, a->orderTime.second);
        snprintf(tb, sizeof tb, "%02d:%02d:%02d", b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
        printf("%-14s | %-22s | %-22s\n", "Order time", ta, tb);
        snprintf(ta, sizeof ta, "%02d:%02d:%02d", a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second);
        snprintf(tb, sizeof tb, "%02d:%02d:%02d", b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
        printf("%-14s | %-22s | %-22s\n", "Delivery time", ta, tb);
    }
    printf("%-14s | %-22c | %-22c\n", "Pizza size", a->pizzaSize, b->pizzaSize);
    printf("%-14s | %-22.2f | %-22.2f\n", "Price", a->price, b->price);
}

int main(void)
{
    struct PizzaOrder orders[2];
    int i, k;

    /* 1. Read two orders (including nested address and time fields) */
    for (i = 0; i < 2; i++) {
        printf("--- Enter order %d ---\n", i + 1);
        printf("Order ID       : ");
        scanf("%d", &orders[i].orderID);
        printf("Customer name  : ");
        scanf(" %29[^\n]", orders[i].customerName);
        printf("Street         : ");
        scanf(" %39[^\n]", orders[i].address.street);
        printf("City           : ");
        scanf(" %29[^\n]", orders[i].address.city);
        printf("Postal code    : ");
        scanf(" %9s", orders[i].address.postalCode);
        do {
            printf("Order time (hour minute second): ");
            scanf("%d %d %d", &orders[i].orderTime.hour,
                  &orders[i].orderTime.minute, &orders[i].orderTime.second);
        } while (orders[i].orderTime.hour < 0 || orders[i].orderTime.hour > 23 ||
                 orders[i].orderTime.minute < 0 || orders[i].orderTime.minute > 59 ||
                 orders[i].orderTime.second < 0 || orders[i].orderTime.second > 59);
        do {
            printf("Pizza size (S/M/L): ");
            scanf(" %c", &orders[i].pizzaSize);
            orders[i].pizzaSize = (char)toupper((unsigned char)orders[i].pizzaSize);
        } while (orders[i].pizzaSize != 'S' && orders[i].pizzaSize != 'M' &&
                 orders[i].pizzaSize != 'L');
        printf("Price          : ");
        scanf("%f", &orders[i].price);
        orders[i].deliveryTime = orders[i].orderTime;
    }

    /* 1 (cont). Compare the two city names letter by letter with a for loop */
    {
        const char *c1 = orders[0].address.city;
        const char *c2 = orders[1].address.city;
        int result = 0;   /* <0: first city first, >0: second city first */
        for (k = 0; result == 0; k++) {
            int a = tolower((unsigned char)c1[k]);
            int b = tolower((unsigned char)c2[k]);
            if (a != b)
                result = a - b;
            if (a == '\0' || b == '\0')
                break;
        }
        printf("\n");
        if (result < 0)
            printf("City that comes first alphabetically: %s\n", c1);
        else if (result > 0)
            printf("City that comes first alphabetically: %s\n", c2);
        else
            printf("Both orders have the same city: %s\n", c1);
    }

    /* 2. Check each postal code with a while loop */
    for (i = 0; i < 2; i++) {
        int j = 0, valid = 1;
        while (orders[i].address.postalCode[j] != '\0') {
            if (!isdigit((unsigned char)orders[i].address.postalCode[j]))
                valid = 0;
            j++;
        }
        if (!valid)
            printf("Order %d postal code: Invalid\n", orders[i].orderID);
        else
            printf("Order %d postal code: OK\n", orders[i].orderID);
    }

    /* 2 (cont). Which order was placed earlier (total seconds from midnight) */
    {
        int s1 = orders[0].orderTime.hour * 3600 + orders[0].orderTime.minute * 60 +
                 orders[0].orderTime.second;
        int s2 = orders[1].orderTime.hour * 3600 + orders[1].orderTime.minute * 60 +
                 orders[1].orderTime.second;
        if (s1 < s2)
            printf("Order %d was placed earlier.\n", orders[0].orderID);
        else if (s2 < s1)
            printf("Order %d was placed earlier.\n", orders[1].orderID);
        else
            printf("Both orders were placed at the same time.\n");
    }

    /* 3. Swap the orders and show names before and after */
    printf("\nBefore swap: A = %s, B = %s\n",
           orders[0].customerName, orders[1].customerName);
    swapOrders(&orders[0], &orders[1]);
    printf("After  swap: A = %s, B = %s\n",
           orders[0].customerName, orders[1].customerName);

    /* 4. Ask for minutes to add (1-120) with do-while, compute deliveryTime */
    {
        int add;
        do {
            printf("\nMinutes to add for delivery (1-120): ");
            scanf("%d", &add);
        } while (add < 1 || add > 120);

        for (i = 0; i < 2; i++) {
            TimeStamp t = orders[i].orderTime;
            t.minute += add;
            while (t.minute >= 60) {     /* carry minutes into hours */
                t.minute -= 60;
                t.hour += 1;
            }
            if (t.hour >= 24) {          /* passed midnight */
                t.hour -= 24;
                printf("Order %d: Next day delivery\n", orders[i].orderID);
            }
            orders[i].deliveryTime = t;
        }
    }

    /* 5. Side-by-side comparison and highest price (for loop) */
    printComparison(&orders[0], &orders[1]);

    {
        int best = 0;
        for (i = 1; i < 2; i++)
            if (orders[i].price > orders[best].price)
                best = i;
        printf("\n");
        if (orders[0].price == orders[1].price)
            printf("Both orders have the same price.\n");
        else
            printf("Order %d has the higher price. Difference: %.2f\n",
                   orders[best].orderID, orders[best].price - orders[1 - best].price);
    }

    return 0;
}
