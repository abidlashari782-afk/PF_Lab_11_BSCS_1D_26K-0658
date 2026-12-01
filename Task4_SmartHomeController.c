/* Lab 11 - Task 4: Smart Home Device Controller (Structure Pointer) */
#include <stdio.h>
#include <ctype.h>

#define MAX 50
#define RATE_PER_KWH 15.0f

typedef struct {
    char  deviceName[30];
    char  deviceType;   /* 'L' = Light, 'F' = Fan, 'C' = AC */
    float powerRating;  /* Watts consumed when ON */
    int   isOn;         /* 1 = ON, 0 = OFF */
    int   level;        /* Brightness/Speed (0-5) */
    float hoursUsed;    /* Total hours used today */
} Device;

const char *typeName(char t)
{
    switch (t) {
        case 'L': return "Light";
        case 'F': return "Fan";
        default:  return "AC";
    }
}

/* 2. Flip isOn. Turning ON sets level 3, turning OFF sets level 0 */
void toggleDevice(Device *d)
{
    if (d->isOn) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

/* 3. Reject levels outside 0-5 and any change on an OFF device */
void setLevel(Device *d, int newLevel)
{
    if (newLevel < 0 || newLevel > 5) {
        printf("Rejected: level must be between 0 and 5.\n");
        return;
    }
    if (!d->isOn) {
        printf("Rejected: %s is OFF. Turn it ON first.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
}

/* 4. powerRating x hours x (level / 5.0) if ON, else 0  (result in Wh) */
float calculatePowerUsage(Device *d, float hours)
{
    if (!d->isOn)
        return 0.0f;
    return d->powerRating * hours * (d->level / 5.0f);
}

/* 5. Add to hoursUsed only if the device is ON */
void updateHours(Device *d, float hours)
{
    if (d->isOn)
        d->hoursUsed += hours;
    else
        printf("Not updated: %s is OFF.\n", d->deviceName);
}

/* 7. Living Room Light [Light] : ON (Level 4) : 60W : 3.5 hrs */
void printDeviceStatus(Device *d)
{
    if (d->isOn)
        printf("%s [%s] : ON (Level %d) : %.0fW : %.1f hrs\n", d->deviceName,
               typeName(d->deviceType), d->level, d->powerRating, d->hoursUsed);
    else
        printf("%s [%s] : OFF : %.0fW : %.1f hrs\n", d->deviceName,
               typeName(d->deviceType), d->powerRating, d->hoursUsed);
}

/* 9. Turn OFF every device using pointer arithmetic */
void masterOff(Device *devices, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int pickDevice(int n)
{
    int idx;
    printf("Device number (1-%d): ", n);
    scanf("%d", &idx);
    if (idx < 1 || idx > n) {
        printf("Invalid device number.\n");
        return -1;
    }
    return idx - 1;
}

/* 6, 8, 10. Reports using only pointers to walk the array */
void report(Device *devices, int n)
{
    Device *ptr;
    Device *maxPower = devices, *maxHours = devices;
    int onCount = 0;
    float totalUsage = 0.0f;

    for (ptr = devices; ptr < devices + n; ptr++) {
        if (ptr->isOn)
            onCount++;
        /* current power draw = usage for 1 hour */
        if (calculatePowerUsage(ptr, 1.0f) > calculatePowerUsage(maxPower, 1.0f))
            maxPower = ptr;
        if (ptr->hoursUsed > maxHours->hoursUsed)
            maxHours = ptr;
        totalUsage += calculatePowerUsage(ptr, ptr->hoursUsed);
    }

    printf("\n===== REPORT =====\n");
    printf("Devices currently ON      : %d of %d\n", onCount, n);
    if (calculatePowerUsage(maxPower, 1.0f) > 0.0f)
        printf("Highest current power draw: %s (%.1f W)\n", maxPower->deviceName,
               calculatePowerUsage(maxPower, 1.0f));
    else
        printf("Highest current power draw: none (all devices are OFF)\n");
    printf("Total power consumption   : %.2f Wh (%.3f kWh)\n", totalUsage,
           totalUsage / 1000.0f);
    printf("Most hours used           : %s (%.1f hrs)\n", maxHours->deviceName,
           maxHours->hoursUsed);
    if (maxHours->hoursUsed > 8.0f)
        printf("WARNING: %s has been used for more than 8 hours!\n",
               maxHours->deviceName);
    printf("Total daily energy cost   : Rs. %.2f (at Rs. %.0f per kWh)\n",
           totalUsage / 1000.0f * RATE_PER_KWH, RATE_PER_KWH);
}

int main(void)
{
    Device devices[MAX];
    int n, i, choice;

    do {
        printf("Number of devices (1-%d): ", MAX);
        scanf("%d", &n);
    } while (n < 1 || n > MAX);

    /* 1. Take details for N devices */
    for (i = 0; i < n; i++) {
        printf("\n--- Device %d ---\n", i + 1);
        printf("Name: ");
        scanf(" %29[^\n]", devices[i].deviceName);
        do {
            printf("Type (L = Light, F = Fan, C = AC): ");
            scanf(" %c", &devices[i].deviceType);
            devices[i].deviceType = (char)toupper((unsigned char)devices[i].deviceType);
        } while (devices[i].deviceType != 'L' && devices[i].deviceType != 'F' &&
                 devices[i].deviceType != 'C');
        printf("Power rating (Watts): ");
        scanf("%f", &devices[i].powerRating);
        do {
            printf("State (1 = ON, 0 = OFF): ");
            scanf("%d", &devices[i].isOn);
        } while (devices[i].isOn != 0 && devices[i].isOn != 1);
        if (devices[i].isOn) {
            do {
                printf("Level (0-5): ");
                scanf("%d", &devices[i].level);
            } while (devices[i].level < 0 || devices[i].level > 5);
        } else {
            devices[i].level = 0;
        }
        printf("Hours used today: ");
        scanf("%f", &devices[i].hoursUsed);
    }

    do {
        printf("\n===== SMART HOME MENU =====\n");
        printf("1. Toggle a device\n2. Set level\n3. Add hours used\n");
        printf("4. Show all devices\n5. Report\n6. Master OFF\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int k = pickDevice(n);
                if (k >= 0) {
                    toggleDevice(&devices[k]);
                    printDeviceStatus(&devices[k]);
                }
                break;
            }
            case 2: {
                int k = pickDevice(n);
                if (k >= 0) {
                    int lvl;
                    printf("New level (0-5): ");
                    scanf("%d", &lvl);
                    setLevel(&devices[k], lvl);
                    printDeviceStatus(&devices[k]);
                }
                break;
            }
            case 3: {
                int k = pickDevice(n);
                if (k >= 0) {
                    float h;
                    printf("Hours to add: ");
                    scanf("%f", &h);
                    updateHours(&devices[k], h);
                    printDeviceStatus(&devices[k]);
                }
                break;
            }
            case 4:
                for (i = 0; i < n; i++)
                    printDeviceStatus(&devices[i]);
                break;
            case 5:
                report(devices, n);
                break;
            case 6:
                masterOff(devices, n);
                printf("All devices turned OFF.\n");
                break;
            case 0:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}
