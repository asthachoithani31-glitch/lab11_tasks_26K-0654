#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int sameName(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

int findMedicine(Medicine *m, int n, const char *name) {
    int i;
    for (i = 0; i < n; i++) {
        if (sameName(m[i].medicineName, name))
            return i;
    }
    return -1;
}

void printMedicine(Medicine *m) {
    printf("%-20s Qty: %-5d Price: Rs. %-8.2f Reorder: %-4d Expiry: %02d/%d\n", m->medicineName,
           m->quantityAvailable, m->unitPrice, m->reorderLevel, m->expiry.month, m->expiry.year);
}

void displayAll(Medicine *m, int n) {
    int i;
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    for (i = 0; i < n; i++)
        printMedicine(&m[i]);
}

int main() {
    Medicine *meds = (Medicine *)malloc(sizeof(Medicine));
    int count = 0, choice, i;

    if (meds == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    do {
        printf("\n===== MEDICATION INVENTORY =====\n");
        printf("1. Add medicine\n2. Remove medicine\n3. Sell\n4. Restock\n5. Search\n");
        printf("6. Low-stock alerts\n7. Total value & highest stock value\n");
        printf("8. Expired / expiring soon\n9. Display inventory\n10. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Medicine m;
            printf("Medicine name: ");
            scanf(" %39[^\n]", m.medicineName);
            printf("Quantity: ");
            scanf("%d", &m.quantityAvailable);
            printf("Unit price: ");
            scanf("%f", &m.unitPrice);
            printf("Reorder level: ");
            scanf("%d", &m.reorderLevel);
            printf("Expiry (month year): ");
            scanf("%d %d", &m.expiry.month, &m.expiry.year);

            if (findMedicine(meds, count, m.medicineName) != -1) {
                printf("Medicine already exists. Use Restock instead.\n");
            } else if (m.quantityAvailable < 0 || m.unitPrice < 0 || m.expiry.month < 1 || m.expiry.month > 12) {
                printf("Invalid details. Medicine not added.\n");
            } else {
                Medicine *temp = (Medicine *)realloc(meds, (count + 1) * sizeof(Medicine));
                if (temp == NULL) {
                    printf("Memory allocation failed.\n");
                } else {
                    meds = temp;
                    meds[count] = m;
                    count++;
                    printf("Medicine added.\n");
                }
            }
        }
        else if (choice == 2) {
            char name[40];
            printf("Medicine to remove: ");
            scanf(" %39[^\n]", name);
            int idx = findMedicine(meds, count, name);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                for (i = idx; i < count - 1; i++)
                    meds[i] = meds[i + 1];
                count--;
                Medicine *temp = (Medicine *)realloc(meds, (count > 0 ? count : 1) * sizeof(Medicine));
                if (temp != NULL)
                    meds = temp;
                printf("Medicine removed.\n");
            }
        }
        else if (choice == 3) {
            char name[40];
            int qty;
            printf("Medicine to sell: ");
            scanf(" %39[^\n]", name);
            printf("Quantity: ");
            scanf("%d", &qty);
            int idx = findMedicine(meds, count, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else if (qty < 1)
                printf("Invalid quantity.\n");
            else if (qty > meds[idx].quantityAvailable)
                printf("Sale rejected: only %d in stock.\n", meds[idx].quantityAvailable);
            else {
                meds[idx].quantityAvailable -= qty;
                printf("Sold %d x %s. Bill amount: Rs. %.2f\n", qty, meds[idx].medicineName, qty * meds[idx].unitPrice);
            }
        }
        else if (choice == 4) {
            char name[40];
            int qty;
            printf("Medicine to restock: ");
            scanf(" %39[^\n]", name);
            printf("Quantity to add: ");
            scanf("%d", &qty);
            int idx = findMedicine(meds, count, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else if (qty < 1)
                printf("Invalid quantity.\n");
            else {
                meds[idx].quantityAvailable += qty;
                printf("Restocked. New quantity: %d\n", meds[idx].quantityAvailable);
            }
        }
        else if (choice == 5) {
            char name[40];
            printf("Medicine to search: ");
            scanf(" %39[^\n]", name);
            int idx = findMedicine(meds, count, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else
                printMedicine(&meds[idx]);
        }
        else if (choice == 6) {
            int found = 0;
            for (i = 0; i < count; i++) {
                if (meds[i].quantityAvailable < meds[i].reorderLevel) {
                    printf("LOW STOCK: %s (%d left, reorder level %d)\n", meds[i].medicineName,
                           meds[i].quantityAvailable, meds[i].reorderLevel);
                    found = 1;
                }
            }
            if (!found)
                printf("No low-stock medicines.\n");
        }
        else if (choice == 7) {
            if (count == 0) {
                printf("Inventory is empty.\n");
            } else {
                float total = 0;
                int best = 0;
                for (i = 0; i < count; i++) {
                    float value = meds[i].quantityAvailable * meds[i].unitPrice;
                    total += value;
                    if (value > meds[best].quantityAvailable * meds[best].unitPrice)
                        best = i;
                }
                printf("Total inventory value: Rs. %.2f\n", total);
                printf("Highest stock value  : %s (Rs. %.2f)\n", meds[best].medicineName,
                       meds[best].quantityAvailable * meds[best].unitPrice);
            }
        }
        else if (choice == 8) {
            Date now;
            int found = 0;
            printf("Current month and year: ");
            scanf("%d %d", &now.month, &now.year);
            for (i = 0; i < count; i++) {
                int diff = (meds[i].expiry.year - now.year) * 12 + (meds[i].expiry.month - now.month);
                if (diff < 0) {
                    printf("EXPIRED: %s (%02d/%d)\n", meds[i].medicineName, meds[i].expiry.month, meds[i].expiry.year);
                    found = 1;
                } else if (diff <= 3) {
                    printf("EXPIRING SOON: %s (%02d/%d)\n", meds[i].medicineName, meds[i].expiry.month, meds[i].expiry.year);
                    found = 1;
                }
            }
            if (!found)
                printf("No expired or soon-to-expire medicines.\n");
        }
        else if (choice == 9) {
            displayAll(meds, count);
        }
    } while (choice != 10);

    printf("\n===== FINAL INVENTORY =====\n");
    displayAll(meds, count);
    free(meds);
    return 0;
}
