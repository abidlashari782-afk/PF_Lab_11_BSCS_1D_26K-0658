/* Lab 11 - Task 1: Coffee Shop Loyalty Card (Structure) */
#include <stdio.h>

typedef struct {
    char  customerName[30];
    int   cardNumber;
    int   cupsBought;
    float totalSpent;
} LoyaltyCard;

/* Takes the structure by value and prints a formatted card */
void printCard(LoyaltyCard c)
{
    printf("============================\n");
    printf("  BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

/* Takes a pointer so the original card is updated */
void addCups(LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main(void)
{
    LoyaltyCard card1, card2;
    LoyaltyCard *cards[2] = { &card1, &card2 };
    int i;

    /* 1. Read both cards directly in main */
    for (i = 0; i < 2; i++) {
        printf("--- Enter details for card %d ---\n", i + 1);
        printf("Customer name : ");
        scanf(" %29[^\n]", cards[i]->customerName);
        printf("Card number   : ");
        scanf("%d", &cards[i]->cardNumber);
        printf("Cups bought   : ");
        scanf("%d", &cards[i]->cupsBought);
        printf("Total spent   : ");
        scanf("%f", &cards[i]->totalSpent);
    }

    /* 2. Compare the two cards directly in main */
    printf("\n");
    if (card1.cupsBought > card2.cupsBought)
        printf("%s has bought more cups (%d vs %d).\n",
               card1.customerName, card1.cupsBought, card2.cupsBought);
    else if (card2.cupsBought > card1.cupsBought)
        printf("%s has bought more cups (%d vs %d).\n",
               card2.customerName, card2.cupsBought, card1.cupsBought);
    else
        printf("Both customers have bought the same number of cups (%d).\n",
               card1.cupsBought);

    /* 3. Print both cards */
    printf("\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    /* 4. Average spent per cup */
    printf("\n");
    for (i = 0; i < 2; i++) {
        if (cards[i]->cupsBought > 0)
            printf("%s: average spent per cup = Rs. %.2f\n",
                   cards[i]->customerName,
                   cards[i]->totalSpent / cards[i]->cupsBought);
        else
            printf("%s: no cups bought yet, average not available.\n",
                   cards[i]->customerName);
    }

    /* 5. Tier using switch on the cups bought (band: 0..3) */
    printf("\n");
    for (i = 0; i < 2; i++) {
        int cups = cards[i]->cupsBought;
        int band;
        if (cups < 10)       band = 0;
        else if (cups < 25)  band = 1;
        else if (cups < 50)  band = 2;
        else                 band = 3;

        printf("%s's tier: ", cards[i]->customerName);
        switch (band) {
            case 0:  printf("Bronze\n");   break;
            case 1:  printf("Silver\n");   break;
            case 2:  printf("Gold\n");     break;
            default: printf("Platinum\n"); break;
        }
    }

    /* 6. Add new purchases with addCups, then apply bonus cups in main */
    for (i = 0; i < 2; i++) {
        int   newCups;
        float price;
        int   pool, bonus = 0;

        printf("\nNew purchase for %s - cups: ", cards[i]->customerName);
        scanf("%d", &newCups);
        printf("Price per cup: ");
        scanf("%f", &price);

        addCups(cards[i], newCups, price);

        /* Bonus: every 10 cups earns 1 free cup. Free cups count towards
           the next bonus, so keep looping until no more can be added. */
        pool = newCups;
        while (pool >= 10) {
            int b = pool / 10;       /* free cups earned this round   */
            bonus += b;
            pool = pool % 10 + b;    /* leftover + free cups go again */
        }
        cards[i]->cupsBought += bonus;
        printf("Bonus cups added: %d\n", bonus);
    }

    /* 7. Print both cards again after the update */
    printf("\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    return 0;
}
