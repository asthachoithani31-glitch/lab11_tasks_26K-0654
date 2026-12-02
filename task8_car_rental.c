#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType;     
    int duration;
    char unit;         
    float totalCost;
} Rental;


const float hourlyRate[3] = { 500, 800, 1500 };
const float dailyRate[3]  = { 8000, 12000, 22000 };
const int fleetSize[3]    = { 3, 2, 1 };
const char *typeName[3]   = { "Economy", "Sedan", "Luxury" };

int typeIndex(char c) {
    if (c == 'E') return 0;
    if (c == 'S') return 1;
    return 2;
}

int toHours(const Rental *r) {
    return (r->unit == 'D') ? r->duration * 24 : r->duration;
}

void computeBill(const Rental *r, float *rate, float *base, float *discPct,
                 float *discAmt, float *tax, float *total) {
    int t = typeIndex(r->carType);
    float days = toHours(r) / 24.0f;

    *rate = (r->unit == 'D') ? dailyRate[t] : hourlyRate[t];
    *base = *rate * r->duration;

    if (days > 7) *discPct = 10;
    else if (days > 3) *discPct = 5;
    else *discPct = 0;

    *discAmt = *base * (*discPct / 100.0f);
    *tax = (*base - *discAmt) * 0.16f;
    *total = *base - *discAmt + *tax;
}

void printInvoice(const Rental *r) {
    float rate, base, discPct, discAmt, tax, total;
    computeBill(r, &rate, &base, &discPct, &discAmt, &tax, &total);

    printf("\n------------- INVOICE -------------\n");
    printf("Customer : %s\n", r->customerName);
    printf("Car type : %s\n", typeName[typeIndex(r->carType)]);
    printf("Duration : %d %s (%d hours)\n", r->duration, r->unit == 'D' ? "day(s)" : "hour(s)", toHours(r));
    printf("Rate     : Rs. %.2f per %s\n", rate, r->unit == 'D' ? "day" : "hour");
    printf("Subtotal : Rs. %.2f\n", base);
    printf("Discount : %.0f%% (Rs. %.2f)\n", discPct, discAmt);
    printf("Tax 16%%  : Rs. %.2f\n", tax);
    printf("TOTAL    : Rs. %.2f\n", total);
    printf("-----------------------------------\n");
}

int main() {
    Rental *rentals = NULL;
    int count = 0, choice;
    Rental *p;

    do {
        printf("\n===== CAR RENTAL =====\n");
        printf("1. Rent a car\n2. End-of-day report\n3. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Rental r;
            int t, used = 0;

            printf("Customer name: ");
            scanf(" %49[^\n]", r.customerName);
            printf("Car type (E = Economy, S = Sedan, L = Luxury): ");
            scanf(" %c", &r.carType);
            r.carType = toupper(r.carType);
            printf("Duration: ");
            scanf("%d", &r.duration);
            printf("Unit (H = hours, D = days): ");
            scanf(" %c", &r.unit);
            r.unit = toupper(r.unit);

            if ((r.carType != 'E' && r.carType != 'S' && r.carType != 'L') ||
                (r.unit != 'H' && r.unit != 'D') || r.duration < 1) {
                printf("Invalid input. Rental rejected.\n");
            } else {
                t = typeIndex(r.carType);
                for (p = rentals; p < rentals + count; p++) {
                    if (typeIndex(p->carType) == t)
                        used++;
                }
                if (used >= fleetSize[t]) {
                    printf("Sorry, no %s car is available.\n", typeName[t]);
                } else {
                    float rate, base, dp, da, tax;
                    computeBill(&r, &rate, &base, &dp, &da, &tax, &r.totalCost);
                    Rental *temp = (Rental *)realloc(rentals, (count + 1) * sizeof(Rental));
                    if (temp == NULL) {
                        printf("Memory allocation failed.\n");
                    } else {
                        rentals = temp;
                        rentals[count] = r;
                        count++;
                        printf("Rental recorded. Amount payable: Rs. %.2f\n", r.totalCost);
                    }
                }
            }
        }
        else if (choice == 2) {
            if (count == 0) {
                printf("No rentals today.\n");
            } else {
                int totalHours = 0, maxHours = 0;
                float revenue = 0, typeRevenue[3] = { 0, 0, 0 };
                Rental *maxRental = rentals;

                for (p = rentals; p < rentals + count; p++) {
                    int h = toHours(p);
                    totalHours += h;
                    if (h > maxHours) {
                        maxHours = h;
                        maxRental = p;
                    }
                    revenue += p->totalCost;
                    typeRevenue[typeIndex(p->carType)] += p->totalCost;
                    printInvoice(p);
                }

                printf("\n===== DAY SUMMARY =====\n");
                printf("Total rental time    : %d hours\n", totalHours);
                printf("Longest rental       : %d hours by %s\n", maxHours, maxRental->customerName);
                printf("Average duration     : %.2f hours\n", (float)totalHours / count);
                printf("Total revenue        : Rs. %.2f\n", revenue);
                for (int i = 0; i < 3; i++)
                    printf("Revenue (%-8s)   : Rs. %.2f\n", typeName[i], typeRevenue[i]);
            }
        }
    } while (choice != 3);

    free(rentals);
    return 0;
}
