#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-18s | %-22s | %-22s\n", "Field", "Order A", "Order B");
    printf("-------------------------------------------------------------------\n");
    printf("%-18s | %-22d | %-22d\n", "Order ID", a->orderID, b->orderID);
    printf("%-18s | %-22s | %-22s\n", "Customer", a->customerName, b->customerName);
    printf("%-18s | %-22s | %-22s\n", "Street", a->address.street, b->address.street);
    printf("%-18s | %-22s | %-22s\n", "City", a->address.city, b->address.city);
    printf("%-18s | %-22s | %-22s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    char ta[16], tb[16];
    sprintf(ta, "%02d:%02d:%02d", a->orderTime.hour, a->orderTime.minute, a->orderTime.second);
    sprintf(tb, "%02d:%02d:%02d", b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-18s | %-22s | %-22s\n", "Order Time", ta, tb);
    sprintf(ta, "%02d:%02d:%02d", a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second);
    sprintf(tb, "%02d:%02d:%02d", b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-18s | %-22s | %-22s\n", "Delivery Time", ta, tb);
    printf("%-18s | %-22c | %-22c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
    printf("%-18s | %-22.2f | %-22.2f\n", "Price (Rs.)", a->price, b->price);
}

int main() {
    struct PizzaOrder o[2];
    int i, k;

    for (k = 0; k < 2; k++) {
        printf("--- Enter order %d ---\n", k + 1);
        printf("Order ID: ");
        scanf("%d", &o[k].orderID);
        printf("Customer name: ");
        scanf(" %29[^\n]", o[k].customerName);
        printf("Street: ");
        scanf(" %39[^\n]", o[k].address.street);
        printf("City: ");
        scanf(" %29[^\n]", o[k].address.city);
        printf("Postal code: ");
        scanf(" %9s", o[k].address.postalCode);
        printf("Order time (hour minute second): ");
        scanf("%d %d %d", &o[k].orderTime.hour, &o[k].orderTime.minute, &o[k].orderTime.second);
        printf("Pizza size (S/M/L): ");
        scanf(" %c", &o[k].pizzaSize);
        printf("Price: ");
        scanf("%f", &o[k].price);
        o[k].deliveryTime = o[k].orderTime;
    }

    
    int result = 0;
    for (i = 0; ; i++) {
        char c1 = tolower(o[0].address.city[i]);
        char c2 = tolower(o[1].address.city[i]);
        if (c1 != c2) {
            result = (c1 < c2) ? 1 : 2;
            break;
        }
        if (c1 == '\0')
            break;
    }
    if (result == 1)
        printf("\n'%s' comes first alphabetically.\n", o[0].address.city);
    else if (result == 2)
        printf("\n'%s' comes first alphabetically.\n", o[1].address.city);
    else
        printf("\nBoth cities are the same.\n");

  
    for (k = 0; k < 2; k++) {
        i = 0;
        while (o[k].address.postalCode[i] != '\0') {
            if (!isdigit(o[k].address.postalCode[i])) {
                printf("Order %d postal code: Invalid\n", k + 1);
                break;
            }
            i++;
        }
    }

    
    int s1 = o[0].orderTime.hour * 3600 + o[0].orderTime.minute * 60 + o[0].orderTime.second;
    int s2 = o[1].orderTime.hour * 3600 + o[1].orderTime.minute * 60 + o[1].orderTime.second;
    if (s1 < s2)
        printf("Order 1 was placed earlier.\n");
    else if (s2 < s1)
        printf("Order 2 was placed earlier.\n");
    else
        printf("Both orders were placed at the same time.\n");

  
    printf("\nBefore swap: %s, %s\n", o[0].customerName, o[1].customerName);
    swapOrders(&o[0], &o[1]);
    printf("After swap : %s, %s\n", o[0].customerName, o[1].customerName);

   
    int mins;
    do {
        printf("\nMinutes to add (1-120): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 120);

    for (k = 0; k < 2; k++) {
        o[k].deliveryTime = o[k].orderTime;
        o[k].deliveryTime.minute += mins;
        while (o[k].deliveryTime.minute >= 60) {
            o[k].deliveryTime.minute -= 60;
            o[k].deliveryTime.hour++;
            if (o[k].deliveryTime.hour == 24) {
                o[k].deliveryTime.hour = 0;
                printf("Order %d (%s): Next day delivery\n", o[k].orderID, o[k].customerName);
            }
        }
    }

   
    printComparison(&o[0], &o[1]);

  
    int highest = 0;
    for (i = 1; i < 2; i++) {
        if (o[i].price > o[highest].price)
            highest = i;
    }
    int other = 1 - highest;
    if (o[highest].price == o[other].price)
        printf("\nBoth orders have the same price.\n");
    else
        printf("\n%s's order has the higher price. Difference: Rs. %.2f\n",
               o[highest].customerName, o[highest].price - o[other].price);

    return 0;
}
