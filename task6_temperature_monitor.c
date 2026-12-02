#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

void showReport(Reading *r, int n, float highT, float lowT) {
    int i;
    if (n == 0) {
        printf("No readings to report.\n");
        return;
    }

    printf("\n===== ALL READINGS =====\n");
    for (i = 0; i < n; i++)
        printf("%d. %02d:%02d  %.1f C\n", i + 1, r[i].hour, r[i].minute, r[i].temperature);

    int maxI = 0, minI = 0, highCount = 0, lowCount = 0;
    float sum = 0;
    for (i = 0; i < n; i++) {
        if (r[i].temperature > r[maxI].temperature) maxI = i;
        if (r[i].temperature < r[minI].temperature) minI = i;
        if (r[i].temperature > highT) highCount++;
        if (r[i].temperature < lowT) lowCount++;
        sum += r[i].temperature;
    }

    printf("\n===== SUMMARY =====\n");
    printf("Highest: %.1f C at %02d:%02d\n", r[maxI].temperature, r[maxI].hour, r[maxI].minute);
    printf("Lowest : %.1f C at %02d:%02d\n", r[minI].temperature, r[minI].hour, r[minI].minute);
    printf("Readings above high threshold (%.1f): %d\n", highT, highCount);
    printf("Readings below low threshold (%.1f) : %d\n", lowT, lowCount);
    printf("Average temperature: %.2f C\n", sum / n);
    printf("Temperature range  : %.2f C\n", r[maxI].temperature - r[minI].temperature);

   
    int found = 0;
    for (i = 1; i < n; i++) {
        float diff = r[i].temperature - r[i - 1].temperature;
        if (fabs(diff) > 5) {
            printf("Sudden change of %.1f C between %02d:%02d and %02d:%02d\n", diff,
                   r[i - 1].hour, r[i - 1].minute, r[i].hour, r[i].minute);
            found = 1;
        }
    }
    if (!found)
        printf("No sudden changes (more than 5 C) detected.\n");

  
    int bestLen = 0, bestStart = 0, curLen = 0;
    for (i = 0; i < n; i++) {
        if (r[i].temperature > highT) {
            curLen++;
            if (curLen > bestLen) {
                bestLen = curLen;
                bestStart = i - curLen + 1;
            }
        } else {
            curLen = 0;
        }
    }
    if (bestLen == 0)
        printf("No high alert period.\n");
    else
        printf("Longest continuous alert: %d reading(s), from %02d:%02d to %02d:%02d\n", bestLen,
               r[bestStart].hour, r[bestStart].minute,
               r[bestStart + bestLen - 1].hour, r[bestStart + bestLen - 1].minute);
}

int main() {
    Reading *readings = (Reading *)malloc(sizeof(Reading));
    int count = 0, choice, i;
    float highT, lowT;

    if (readings == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("High alert threshold (C): ");
    scanf("%f", &highT);
    printf("Low alert threshold (C): ");
    scanf("%f", &lowT);

    do {
        printf("\n===== TEMPERATURE MONITOR =====\n");
        printf("1. Add reading\n2. Delete reading\n3. Show report\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int h, m;
            float t;
            printf("Hour (0-23): ");
            scanf("%d", &h);
            printf("Minute (0-59): ");
            scanf("%d", &m);
            printf("Temperature (C): ");
            scanf("%f", &t);

            if (h < 0 || h > 23 || m < 0 || m > 59) {
                printf("Invalid time. Reading rejected.\n");
            } else if (count > 0 && (h * 60 + m) < (readings[count - 1].hour * 60 + readings[count - 1].minute)) {
                printf("Time is earlier than the previous reading. Reading rejected.\n");
            } else {
                Reading *temp = (Reading *)realloc(readings, (count + 1) * sizeof(Reading));
                if (temp == NULL) {
                    printf("Memory allocation failed.\n");
                } else {
                    readings = temp;
                    readings[count].hour = h;
                    readings[count].minute = m;
                    readings[count].temperature = t;
                    count++;
                    printf("Reading added.\n");
                }
            }
        }
        else if (choice == 2) {
            int num;
            printf("Reading number to delete (1-%d): ", count);
            scanf("%d", &num);
            if (num < 1 || num > count) {
                printf("Invalid reading number.\n");
            } else {
                for (i = num - 1; i < count - 1; i++)
                    readings[i] = readings[i + 1];
                count--;
                Reading *temp = (Reading *)realloc(readings, (count > 0 ? count : 1) * sizeof(Reading));
                if (temp != NULL)
                    readings = temp;
                printf("Reading deleted.\n");
            }
        }
        else if (choice == 3) {
            showReport(readings, count, highT, lowT);
        }
    } while (choice != 4);

    free(readings);
    return 0;
}
