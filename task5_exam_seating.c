#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int i;
    int len = strlen(roll);
    if (len < 6 || len > 12)
        return 0;
    for (i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    }
    return 1;
}

int compareIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int x = tolower((unsigned char)a[i]);
        int y = tolower((unsigned char)b[i]);
        if (x != y)
            return x - y;
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

int findRoll(Seat *arr, int n, const char *roll) {
    int i;
    for (i = 0; i < n; i++) {
        if (compareIgnoreCase(arr[i].rollNumber, roll) == 0)
            return i;
    }
    return -1;
}

void sortByRoll(Seat *arr, int n) {
    int i, j;
    Seat temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (compareIgnoreCase(arr[j].rollNumber, arr[j + 1].rollNumber) > 0) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void assignSeats(Seat *arr, int n, int capacity) {
    int i;
    for (i = 0; i < n; i++) {
        arr[i].hallNumber = i / capacity + 1;
        snprintf(arr[i].seatNumber, sizeof(arr[i].seatNumber), "H%d-S%02d", arr[i].hallNumber, (i % capacity + 1) % 100);
    }
}

void displayPlan(Seat *arr, int n) {
    int i, h;
    int maxHall;
    if (n == 0) {
        printf("No students registered.\n");
        return;
    }
    maxHall = arr[n - 1].hallNumber;
    for (h = 1; h <= maxHall; h++) {
        printf("\n=== HALL %d ===\n", h);
        printf("%-8s %-15s %s\n", "Seat", "Roll Number", "Name");
        for (i = 0; i < n; i++) {
            if (arr[i].hallNumber == h)
                printf("%-8s %-15s %s\n", arr[i].seatNumber, arr[i].rollNumber, arr[i].studentName);
        }
    }
}

int main() {
    int capacity, count = 0, choice, i;
    Seat *seats = (Seat *)malloc(sizeof(Seat));
    if (seats == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    do {
        printf("Enter hall capacity (seats per hall): ");
        scanf("%d", &capacity);
    } while (capacity < 1);

    do {
        printf("\n===== EXAM SEATING SYSTEM =====\n");
        printf("1. Add student\n2. Remove student\n3. Search by roll number\n");
        printf("4. Display seating plan\n5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[100], roll[50];
            printf("Student name: ");
            scanf(" %99[^\n]", name);
            printf("Roll number: ");
            scanf(" %49s", roll);

            if (!isValidRoll(roll)) {
                printf("Invalid roll number (6-12 letters/digits only).\n");
            } else if (findRoll(seats, count, roll) != -1) {
                printf("Duplicate roll number. Student not added.\n");
            } else {
                Seat *temp = (Seat *)realloc(seats, (count + 1) * sizeof(Seat));
                if (temp == NULL) {
                    printf("Memory allocation failed.\n");
                } else {
                    seats = temp;
                    seats[count].studentName = (char *)malloc(strlen(name) + 1);
                    strcpy(seats[count].studentName, name);
                    strcpy(seats[count].rollNumber, roll);
                    count++;
                    sortByRoll(seats, count);
                    assignSeats(seats, count, capacity);
                    printf("Student added.\n");
                }
            }
        }
        else if (choice == 2) {
            char roll[50];
            printf("Roll number to remove: ");
            scanf(" %49s", roll);
            int idx = findRoll(seats, count, roll);
            if (idx == -1) {
                printf("Student not found.\n");
            } else {
                free(seats[idx].studentName);
                for (i = idx; i < count - 1; i++)
                    seats[i] = seats[i + 1];
                count--;
                Seat *temp = (Seat *)realloc(seats, (count > 0 ? count : 1) * sizeof(Seat));
                if (temp != NULL)
                    seats = temp;
                assignSeats(seats, count, capacity);
                printf("Student removed.\n");
            }
        }
        else if (choice == 3) {
            char roll[50];
            printf("Roll number to search: ");
            scanf(" %49s", roll);
            int idx = findRoll(seats, count, roll);
            if (idx == -1)
                printf("Student not found.\n");
            else
                printf("%s (%s) -> Hall %d, Seat %s\n", seats[idx].studentName, seats[idx].rollNumber,
                       seats[idx].hallNumber, seats[idx].seatNumber);
        }
        else if (choice == 4) {
            sortByRoll(seats, count);
            assignSeats(seats, count, capacity);
            displayPlan(seats, count);
        }
    } while (choice != 5);

   
    sortByRoll(seats, count);
    assignSeats(seats, count, capacity);
    printf("\n--- FINAL SEATING PLAN ---");
    displayPlan(seats, count);

    for (i = 0; i < count; i++)
        free(seats[i].studentName);
    free(seats);
    return 0;
}
