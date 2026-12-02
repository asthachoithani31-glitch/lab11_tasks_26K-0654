#include <stdio.h>
#include <string.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard c1, c2;
    LoyaltyCard *cards[2] = { &c1, &c2 };
    int i;

    
    for (i = 0; i < 2; i++) {
        printf("--- Enter details for card %d ---\n", i + 1);
        printf("Customer name: ");
        scanf(" %29[^\n]", cards[i]->customerName);
        printf("Card number: ");
        scanf("%d", &cards[i]->cardNumber);
        printf("Cups bought: ");
        scanf("%d", &cards[i]->cupsBought);
        printf("Total spent (Rs.): ");
        scanf("%f", &cards[i]->totalSpent);
    }

   
    printf("\n");
    if (c1.cupsBought > c2.cupsBought)
        printf("%s has bought more cups.\n", c1.customerName);
    else if (c2.cupsBought > c1.cupsBought)
        printf("%s has bought more cups.\n", c2.customerName);
    else
        printf("Both customers have bought the same number of cups.\n");

  
    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    
    printf("\n");
    for (i = 0; i < 2; i++) {
        float avg = 0;
        if (cards[i]->cupsBought > 0)
            avg = cards[i]->totalSpent / cards[i]->cupsBought;
        printf("%s: average spent per cup = Rs. %.2f\n", cards[i]->customerName, avg);
    }

    /* Tier using switch */
    printf("\n");
    for (i = 0; i < 2; i++) {
        int band;
        int cups = cards[i]->cupsBought;
        if (cups < 10) band = 0;
        else if (cups < 25) band = 1;
        else if (cups < 50) band = 2;
        else band = 3;

        printf("%s's tier: ", cards[i]->customerName);
        switch (band) {
            case 0: printf("Bronze\n"); break;
            case 1: printf("Silver\n"); break;
            case 2: printf("Gold\n"); break;
            case 3: printf("Platinum\n"); break;
        }
    }

    
    for (i = 0; i < 2; i++) {
        int cups;
        float price;
        printf("\nNew purchase for %s - cups: ", cards[i]->customerName);
        scanf("%d", &cups);
        printf("Price per cup (Rs.): ");
        scanf("%f", &price);
        addCups(cards[i], cups, price);
    }

  
    for (i = 0; i < 2; i++) {
        int pending = cards[i]->cupsBought;   
        int totalBonus = 0;
        while (pending >= 10) {
            int bonus = pending / 10;
            cards[i]->cupsBought += bonus;
            totalBonus += bonus;
            pending = pending % 10 + bonus;
        }
        printf("\n%s earned %d bonus cup(s).\n", cards[i]->customerName, totalBonus);
    }

   
    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    return 0;
}
