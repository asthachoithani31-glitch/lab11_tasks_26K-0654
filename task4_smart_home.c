#include <stdio.h>
#include <string.h>

#define MAX 50

typedef struct {
    char deviceName[30];
    char deviceType;     
    float powerRating;   
    int isOn;
    int level;           
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn == 1) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Error: level must be between 0 and 5.\n");
        return;
    }
    if (d->isOn == 0) {
        printf("Error: %s is OFF. Turn it ON first.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (d->isOn)
        return d->powerRating * hours * (d->level / 5.0f);
    return 0;
}

void updateHours(Device *d, float hours) {
    if (d->isOn)
        d->hoursUsed += hours;
    else
        printf("%s is OFF, hours not added.\n", d->deviceName);
}

void printDeviceStatus(Device *d) {
    const char *type;
    if (d->deviceType == 'L') type = "Light";
    else if (d->deviceType == 'F') type = "Fan";
    else type = "AC";

    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n", d->deviceName, type,
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    int i;
    for (i = 0; i < n; i++) {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int main() {
    Device devices[MAX];
    int n, i;

    do {
        printf("How many devices (1-%d)? ", MAX);
        scanf("%d", &n);
    } while (n < 1 || n > MAX);

    for (i = 0; i < n; i++) {
        printf("\n--- Device %d ---\n", i + 1);
        printf("Name: ");
        scanf(" %29[^\n]", devices[i].deviceName);
        do {
            printf("Type (L = Light, F = Fan, C = AC): ");
            scanf(" %c", &devices[i].deviceType);
        } while (devices[i].deviceType != 'L' && devices[i].deviceType != 'F' && devices[i].deviceType != 'C');
        printf("Power rating (Watts): ");
        scanf("%f", &devices[i].powerRating);
        printf("Is it ON? (1 = ON, 0 = OFF): ");
        scanf("%d", &devices[i].isOn);
        if (devices[i].isOn) {
            do {
                printf("Level (1-5): ");
                scanf("%d", &devices[i].level);
            } while (devices[i].level < 1 || devices[i].level > 5);
        } else {
            devices[i].level = 0;
        }
        printf("Hours used today: ");
        scanf("%f", &devices[i].hoursUsed);
    }

    /* Try out the control functions */
    int idx, lvl;
    float extra;
    printf("\nToggle which device number (1-%d)? ", n);
    scanf("%d", &idx);
    if (idx >= 1 && idx <= n) {
        toggleDevice(&devices[idx - 1]);
        printf("Toggled. ");
        printDeviceStatus(&devices[idx - 1]);
    }

    printf("Set level - device number (1-%d): ", n);
    scanf("%d", &idx);
    printf("New level: ");
    scanf("%d", &lvl);
    if (idx >= 1 && idx <= n)
        setLevel(&devices[idx - 1], lvl);

    printf("Add hours - device number (1-%d): ", n);
    scanf("%d", &idx);
    printf("Hours to add: ");
    scanf("%f", &extra);
    if (idx >= 1 && idx <= n)
        updateHours(&devices[idx - 1], extra);

    
    printf("\n===== DEVICE STATUS =====\n");
    for (i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        printDeviceStatus(ptr);
    }

  
    int onCount = 0;
    float totalUsage = 0;      
    float maxUsage = -1;
    Device *maxPowerDevice = &devices[0];
    Device *maxHoursDevice = &devices[0];

    for (i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        float usage = calculatePowerUsage(ptr, ptr->hoursUsed);

        if (ptr->isOn)
            onCount++;
        if (usage > maxUsage) {
            maxUsage = usage;
            maxPowerDevice = ptr;
        }
        if (ptr->hoursUsed > maxHoursDevice->hoursUsed)
            maxHoursDevice = ptr;
        totalUsage += usage;
    }

    printf("\nDevices currently ON: %d\n", onCount);
    printf("Device consuming the most power: %s (%.2f Wh)\n", maxPowerDevice->deviceName, maxUsage);
    printf("Total power consumption: %.2f Wh (%.3f kWh)\n", totalUsage, totalUsage / 1000);
    printf("Device with most hours used: %s (%.1f hrs)\n", maxHoursDevice->deviceName, maxHoursDevice->hoursUsed);
    if (maxHoursDevice->hoursUsed > 8)
        printf("WARNING: %s has been used for more than 8 hours today!\n", maxHoursDevice->deviceName);

    printf("Total daily energy cost: Rs. %.2f (at Rs. 15 per kWh)\n", (totalUsage / 1000) * 15);

    
    masterOff(devices, n);
    printf("\n===== AFTER MASTER OFF =====\n");
    for (i = 0; i < n; i++)
        printDeviceStatus(&devices[i]);

    return 0;
}
