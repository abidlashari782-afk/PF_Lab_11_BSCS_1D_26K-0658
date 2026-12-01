/* Lab 11 - Task 3: Video Game Character Roster (Structure in Array) */
#include <stdio.h>
#include <ctype.h>

#define MAX 50

typedef struct {
    char  name[30];
    char  classType;   /* 'W', 'M' or 'A' */
    int   health;      /* 100-1000 */
    int   attack;      /* 10-100   */
    int   defense;     /* 10-100   */
    int   speed;       /* 10-100   */
    float powerScore;
} Character;

/* Case-insensitive equality using tolower() */
int sameName(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];   /* both must end together */
}

const char *className(char c)
{
    switch (c) {
        case 'W': return "Warrior";
        case 'M': return "Mage";
        default:  return "Archer";
    }
}

void printRoster(Character *arr, int n)
{
    int i;
    printf("\n%-4s %-20s %-8s %6s %5s %5s %5s %12s\n",
           "No.", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("-----------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-4d %-20s %-8s %6d %5d %5d %5d %12.2f\n", i + 1, arr[i].name,
               className(arr[i].classType), arr[i].health, arr[i].attack,
               arr[i].defense, arr[i].speed, arr[i].powerScore);
}

void printCharacterCard(Character *c)
{
    printf("\n+------------------------------+\n");
    printf("|  %-27s |\n", c->name);
    printf("|  Class : %-18s  |\n", className(c->classType));
    printf("|  HP    : %-18d  |\n", c->health);
    printf("|  ATK   : %-18d  |\n", c->attack);
    printf("|  DEF   : %-18d  |\n", c->defense);
    printf("|  SPD   : %-18d  |\n", c->speed);
    printf("|  POWER : %-18.2f  |\n", c->powerScore);
    printf("+------------------------------+\n");
}

int main(void)
{
    Character roster[MAX];
    int n, i, j;

    do {
        printf("How many characters (1-%d)? ", MAX);
        scanf("%d", &n);
    } while (n < 1 || n > MAX);

    /* 1. Read all details; reject duplicate names (do-while + for) */
    for (i = 0; i < n; i++) {
        int duplicate;
        printf("\n--- Character %d ---\n", i + 1);
        do {
            duplicate = 0;
            printf("Name: ");
            scanf(" %29[^\n]", roster[i].name);
            for (j = 0; j < i; j++) {
                if (sameName(roster[i].name, roster[j].name)) {
                    duplicate = 1;
                    printf("Duplicate name! Please enter a different name.\n");
                    break;
                }
            }
        } while (duplicate);

        do {
            printf("Class (W = Warrior, M = Mage, A = Archer): ");
            scanf(" %c", &roster[i].classType);
            roster[i].classType = (char)toupper((unsigned char)roster[i].classType);
        } while (roster[i].classType != 'W' && roster[i].classType != 'M' &&
                 roster[i].classType != 'A');

        printf("Health (100-1000): ");
        scanf("%d", &roster[i].health);
        printf("Attack (10-100): ");
        scanf("%d", &roster[i].attack);
        printf("Defense (10-100): ");
        scanf("%d", &roster[i].defense);
        printf("Speed (10-100): ");
        scanf("%d", &roster[i].speed);
    }

    /* 2. Validate every stat: for loop with while loops that re-ask */
    for (i = 0; i < n; i++) {
        while (roster[i].health < 100 || roster[i].health > 1000) {
            printf("%s: invalid health. Enter health (100-1000): ", roster[i].name);
            scanf("%d", &roster[i].health);
        }
        while (roster[i].attack < 10 || roster[i].attack > 100) {
            printf("%s: invalid attack. Enter attack (10-100): ", roster[i].name);
            scanf("%d", &roster[i].attack);
        }
        while (roster[i].defense < 10 || roster[i].defense > 100) {
            printf("%s: invalid defense. Enter defense (10-100): ", roster[i].name);
            scanf("%d", &roster[i].defense);
        }
        while (roster[i].speed < 10 || roster[i].speed > 100) {
            printf("%s: invalid speed. Enter speed (10-100): ", roster[i].name);
            scanf("%d", &roster[i].speed);
        }
    }

    /* 3. Power score, then find the highest with a while loop */
    for (i = 0; i < n; i++)
        roster[i].powerScore = roster[i].health * 0.3f + roster[i].attack * 0.3f +
                               roster[i].defense * 0.2f + roster[i].speed * 0.2f;

    int best = 0;
    i = 1;
    while (i < n) {
        if (roster[i].powerScore > roster[best].powerScore)
            best = i;
        i++;
    }
    printf("\nHighest power score: %s (%.2f)\n", roster[best].name,
           roster[best].powerScore);

    /* 4. Count each class (for + if-else), then overpowered warnings */
    int warriors = 0, mages = 0, archers = 0;
    for (i = 0; i < n; i++) {
        if (roster[i].classType == 'W')
            warriors++;
        else if (roster[i].classType == 'M')
            mages++;
        else
            archers++;
    }
    printf("Warriors: %d | Mages: %d | Archers: %d\n", warriors, mages, archers);

    for (i = 0; i < n; i++)
        if (roster[i].powerScore > 700 && roster[i].attack > 80)
            printf("WARNING: %s is overpowered (power %.2f, attack %d)!\n",
                   roster[i].name, roster[i].powerScore, roster[i].attack);

    /* 5. Print the roster and the card of the strongest character */
    printRoster(roster, n);
    printCharacterCard(&roster[best]);

    return 0;
}
