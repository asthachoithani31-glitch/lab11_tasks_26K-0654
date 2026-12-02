#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && isLeap(year))
        return 29;
    return days[month - 1];
}

int validDate(Date d) {
    if (d.year < 1 || d.month < 1 || d.month > 12 || d.day < 1)
        return 0;
    return d.day <= daysInMonth(d.month, d.year);
}

void calculateDueDate(Checkout *c) {
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;
        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

int compareDates(Date a, Date b) {
    if (a.year != b.year) return a.year - b.year;
    if (a.month != b.month) return a.month - b.month;
    return a.day - b.day;
}


int daysBetween(Date a, Date b) {
    int count = 0;
    while (compareDates(a, b) < 0) {
        a.day++;
        if (a.day > daysInMonth(a.month, a.year)) {
            a.day = 1;
            a.month++;
            if (a.month > 12) {
                a.month = 1;
                a.year++;
            }
        }
        count++;
    }
    return count;
}

int booksByMember(Checkout *arr, int n, const char *id) {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(arr[i].memberID, id) == 0)
            count++;
    }
    return count;
}

void displayAll(Checkout *arr, int n) {
    int i;
    if (n == 0) {
        printf("No checkouts.\n");
        return;
    }
    printf("\n%-25s %-10s %-12s %-6s %-12s\n", "Book Title", "Member", "Checkout", "Days", "Due Date");
    printf("-----------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-25s %-10s %02d/%02d/%04d   %-6d %02d/%02d/%04d\n", arr[i].bookTitle, arr[i].memberID,
               arr[i].checkoutTime.day, arr[i].checkoutTime.month, arr[i].checkoutTime.year,
               arr[i].returnDueDays,
               arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year);
    }
}

int main() {
    Checkout *records = (Checkout *)malloc(sizeof(Checkout));
    int count = 0, choice, i, j;

    if (records == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    do {
        printf("\n===== LIBRARY CHECKOUT LOGGER =====\n");
        printf("1. Check out a book\n2. Return a book\n3. List overdue books and fines\n");
        printf("4. Books per member\n5. Display all checkouts\n6. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Checkout c;
            printf("Book title: ");
            scanf(" %59[^\n]", c.bookTitle);
            printf("Member ID: ");
            scanf(" %9s", c.memberID);
            printf("Checkout date (day month year): ");
            scanf("%d %d %d", &c.checkoutTime.day, &c.checkoutTime.month, &c.checkoutTime.year);
            printf("Return period (days): ");
            scanf("%d", &c.returnDueDays);

            if (!validDate(c.checkoutTime)) {
                printf("Invalid date.\n");
            } else if (c.returnDueDays < 1) {
                printf("Return period must be at least 1 day.\n");
            } else if (booksByMember(records, count, c.memberID) >= 3) {
                printf("Error: member %s already has 3 books checked out.\n", c.memberID);
            } else {
                Checkout *temp = (Checkout *)realloc(records, (count + 1) * sizeof(Checkout));
                if (temp == NULL) {
                    printf("Memory allocation failed.\n");
                } else {
                    records = temp;
                    calculateDueDate(&c);
                    records[count] = c;
                    count++;
                    printf("Checked out. Due date: %02d/%02d/%04d\n", c.dueDate.day, c.dueDate.month, c.dueDate.year);
                }
            }
        }
        else if (choice == 2) {
            char title[60], id[10];
            int found = -1;
            printf("Book title: ");
            scanf(" %59[^\n]", title);
            printf("Member ID: ");
            scanf(" %9s", id);
            for (i = 0; i < count; i++) {
                if (strcmp(records[i].bookTitle, title) == 0 && strcmp(records[i].memberID, id) == 0) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("Record not found.\n");
            } else {
                for (i = found; i < count - 1; i++)
                    records[i] = records[i + 1];
                count--;
                Checkout *temp = (Checkout *)realloc(records, (count > 0 ? count : 1) * sizeof(Checkout));
                if (temp != NULL)
                    records = temp;
                printf("Book returned.\n");
            }
        }
        else if (choice == 3) {
            Date today;
            int overdueCount = 0;
            printf("Today's date (day month year): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            if (!validDate(today)) {
                printf("Invalid date.\n");
            } else {
                for (i = 0; i < count; i++) {
                    if (compareDates(records[i].dueDate, today) < 0) {
                        int late = daysBetween(records[i].dueDate, today);
                        printf("OVERDUE: %s (member %s) - %d day(s) late, fine Rs. %d\n",
                               records[i].bookTitle, records[i].memberID, late, late * 20);
                        overdueCount++;
                    }
                }
                if (overdueCount == 0)
                    printf("No overdue books.\n");
            }
        }
        else if (choice == 4) {
            if (count == 0)
                printf("No books checked out.\n");
            for (i = 0; i < count; i++) {
                int seen = 0;
                for (j = 0; j < i; j++) {
                    if (strcmp(records[i].memberID, records[j].memberID) == 0) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen)
                    printf("Member %s: %d book(s)\n", records[i].memberID, booksByMember(records, count, records[i].memberID));
            }
        }
        else if (choice == 5) {
            displayAll(records, count);
        }
    } while (choice != 6);

    free(records);
    return 0;
}
