#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int totalEntries(Gate *g, int n) {
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += g[i].entries;
    return sum;
}

int totalExits(Gate *g, int n) {
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += g[i].exits;
    return sum;
}

int findGate(Gate *g, int n, int id) {
    int i;
    for (i = 0; i < n; i++) {
        if (g[i].gateID == id)
            return i;
    }
    return -1;
}

Gate *addGate(Gate *gates, int *n, int id) {
    Gate *temp = (Gate *)realloc(gates, (*n + 1) * sizeof(Gate));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return gates;
    }
    gates = temp;
    gates[*n].gateID = id;
    gates[*n].entries = 0;
    gates[*n].exits = 0;
    gates[*n].isOpen = 1;
    (*n)++;
    return gates;
}

void showReport(Gate *g, int n, int capacity) {
    int i, total = totalEntries(g, n), inside = total - totalExits(g, n);
    int best = 0;

    printf("\n%-8s %-9s %-7s %-8s %-8s\n", "Gate", "Entries", "Exits", "Status", "Share");
    printf("------------------------------------------\n");
    for (i = 0; i < n; i++) {
        float share = (total > 0) ? (g[i].entries * 100.0f / total) : 0;
        printf("%-8d %-9d %-7d %-8s %.1f%%\n", g[i].gateID, g[i].entries, g[i].exits,
               g[i].isOpen ? "Open" : "Closed", share);
        if (g[i].entries > g[best].entries)
            best = i;
    }
    printf("\nTotal attendees (entries): %d\n", total);
    printf("People currently inside  : %d / %d\n", inside, capacity);
    printf("Highest attendance       : Gate %d (%d entries)\n", g[best].gateID, g[best].entries);
}

void showSorted(Gate *g, int n) {
    int i, j;
    Gate *copy = (Gate *)malloc(n * sizeof(Gate));
    Gate temp;
    if (copy == NULL)
        return;
    for (i = 0; i < n; i++)
        copy[i] = g[i];

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (copy[j].entries < copy[j + 1].entries) {
                temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }

    printf("\nGates sorted by attendance (highest to lowest):\n");
    for (i = 0; i < n; i++)
        printf("Gate %d : %d entries\n", copy[i].gateID, copy[i].entries);
    free(copy);
}

int main() {
    Gate *gates;
    int n = 0, i, capacity, initial, choice, nextID = 1;

    do {
        printf("Maximum venue capacity: ");
        scanf("%d", &capacity);
    } while (capacity < 1);

    do {
        printf("Number of initial gates: ");
        scanf("%d", &initial);
    } while (initial < 1);

    gates = (Gate *)malloc(initial * sizeof(Gate));
    if (gates == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < initial; i++) {
        gates[i].gateID = nextID++;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
        n++;
    }

    do {
        printf("\n===== EVENT ATTENDANCE =====\n");
        printf("1. Record entries\n2. Record exits\n3. Add gate\n4. Close gate\n");
        printf("5. Show report\n6. Show gates sorted by attendance\n7. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            int id, people, idx;
            printf("Gate ID: ");
            scanf("%d", &id);
            idx = findGate(gates, n, id);
            printf("Number of people: ");
            scanf("%d", &people);

            if (idx == -1) {
                printf("Gate not found.\n");
            } else if (people < 1) {
                printf("Invalid number.\n");
            } else {
                int inside = totalEntries(gates, n) - totalExits(gates, n);
                if (choice == 1) {
                    if (!gates[idx].isOpen) {
                        printf("Gate %d is closed. Entries not allowed.\n", id);
                    } else if (inside + people > capacity) {
                        printf("Rejected: this would exceed the maximum capacity of %d.\n", capacity);
                    } else {
                        gates[idx].entries += people;
                        inside += people;
                        printf("%d entered. People inside: %d\n", people, inside);
                        if (inside * 100 >= capacity * 90)
                            printf("WARNING: venue has reached 90%% of its capacity!\n");
                    }
                } else {
                    if (people > inside) {
                        printf("Rejected: only %d people are inside.\n", inside);
                    } else {
                        gates[idx].exits += people;
                        printf("%d left. People inside: %d\n", people, inside - people);
                    }
                }
            }
        }
        else if (choice == 3) {
            gates = addGate(gates, &n, nextID);
            printf("Gate %d added.\n", nextID);
            nextID++;
        }
        else if (choice == 4) {
            int id, idx;
            printf("Gate ID to close: ");
            scanf("%d", &id);
            idx = findGate(gates, n, id);
            if (idx == -1)
                printf("Gate not found.\n");
            else {
                gates[idx].isOpen = 0;
                printf("Gate %d closed.\n", id);
            }
        }
        else if (choice == 5) {
            showReport(gates, n, capacity);
        }
        else if (choice == 6) {
            showSorted(gates, n);
        }
    } while (choice != 7);

    free(gates);
    return 0;
}
