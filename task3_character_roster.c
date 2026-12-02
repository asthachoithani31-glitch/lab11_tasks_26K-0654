#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

int sameName(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

const char *className(char c) {
    if (c == 'W') return "Warrior";
    if (c == 'M') return "Mage";
    return "Archer";
}

void printRoster(Character *arr, int n) {
    int i;
    printf("\n%-20s %-10s %6s %5s %5s %5s %12s\n", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("----------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-20s %-10s %6d %5d %5d %5d %12.2f\n", arr[i].name, className(arr[i].classType),
               arr[i].health, arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    printf("\n+------------------------------+\n");
    printf("| %-28s |\n", c->name);
    printf("| Class : %-20s |\n", className(c->classType));
    printf("+------------------------------+\n");
    printf("| HP    : %-20d |\n", c->health);
    printf("| ATK   : %-20d |\n", c->attack);
    printf("| DEF   : %-20d |\n", c->defense);
    printf("| SPD   : %-20d |\n", c->speed);
    printf("| POWER : %-20.2f |\n", c->powerScore);
    printf("+------------------------------+\n");
}

int main() {
    Character roster[MAX];
    int n, i, j;

    do {
        printf("How many characters (1-%d)? ", MAX);
        scanf("%d", &n);
    } while (n < 1 || n > MAX);

   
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
                    printf("That name already exists. Try again.\n");
                    break;
                }
            }
        } while (duplicate);

        do {
            printf("Class (W = Warrior, M = Mage, A = Archer): ");
            scanf(" %c", &roster[i].classType);
            roster[i].classType = toupper(roster[i].classType);
        } while (roster[i].classType != 'W' && roster[i].classType != 'M' && roster[i].classType != 'A');

        printf("Health (100-1000): ");
        scanf("%d", &roster[i].health);
        printf("Attack (10-100): ");
        scanf("%d", &roster[i].attack);
        printf("Defense (10-100): ");
        scanf("%d", &roster[i].defense);
        printf("Speed (10-100): ");
        scanf("%d", &roster[i].speed);
    }

    
    for (i = 0; i < n; i++) {
        while (roster[i].health < 100 || roster[i].health > 1000) {
            printf("%s: invalid health. Enter again (100-1000): ", roster[i].name);
            scanf("%d", &roster[i].health);
        }
        while (roster[i].attack < 10 || roster[i].attack > 100) {
            printf("%s: invalid attack. Enter again (10-100): ", roster[i].name);
            scanf("%d", &roster[i].attack);
        }
        while (roster[i].defense < 10 || roster[i].defense > 100) {
            printf("%s: invalid defense. Enter again (10-100): ", roster[i].name);
            scanf("%d", &roster[i].defense);
        }
        while (roster[i].speed < 10 || roster[i].speed > 100) {
            printf("%s: invalid speed. Enter again (10-100): ", roster[i].name);
            scanf("%d", &roster[i].speed);
        }
    }

 
    for (i = 0; i < n; i++) {
        roster[i].powerScore = roster[i].health * 0.3f + roster[i].attack * 0.3f
                             + roster[i].defense * 0.2f + roster[i].speed * 0.2f;
    }

  
    int best = 0;
    i = 1;
    while (i < n) {
        if (roster[i].powerScore > roster[best].powerScore)
            best = i;
        i++;
    }
    printf("\nStrongest character: %s (Power Score: %.2f)\n", roster[best].name, roster[best].powerScore);

  
    int warriors = 0, mages = 0, archers = 0;
    for (i = 0; i < n; i++) {
        if (roster[i].classType == 'W') warriors++;
        else if (roster[i].classType == 'M') mages++;
        else archers++;
    }
    printf("Warriors: %d, Mages: %d, Archers: %d\n", warriors, mages, archers);

   
    for (i = 0; i < n; i++) {
        if (roster[i].powerScore > 700 && roster[i].attack > 80)
            printf("WARNING: %s is overpowered!\n", roster[i].name);
    }

    printRoster(roster, n);
    printCharacterCard(&roster[best]);

    return 0;
}
