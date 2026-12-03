#include <stdio.h>

typedef struct
{
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c)
{
    printf("==============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("==============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("==============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main()
{
    LoyaltyCard c1, c2;
    LoyaltyCard *p[2];
    int i, cups, bonus;
    float price, avg;
    char *tier;

    p[0] = &c1;
    p[1] = &c2;

    for (i = 0; i < 2; i++)
    {
        printf("Enter details for card %d\n", i + 1);
        printf("Customer name: ");
        scanf(" %29[^\n]", p[i]->customerName);
        printf("Card number: ");
        scanf("%d", &p[i]->cardNumber);
        printf("Cups bought: ");
        scanf("%d", &p[i]->cupsBought);
        printf("Total spent: ");
        scanf("%f", &p[i]->totalSpent);
    }

    if (c1.cupsBought > c2.cupsBought)
        printf("%s has bought more cups.\n", c1.customerName);
    else if (c2.cupsBought > c1.cupsBought)
        printf("%s has bought more cups.\n", c2.customerName);
    else
        printf("Both customers have bought the same number of cups.\n");

    printCard(c1);
    printCard(c2);

    for (i = 0; i < 2; i++)
    {
        if (p[i]->cupsBought > 0)
            avg = p[i]->totalSpent / p[i]->cupsBought;
        else
            avg = 0;
        printf("%s average spent per cup: Rs. %.2f\n", p[i]->customerName, avg);

        switch (p[i]->cupsBought < 10 ? 0 : p[i]->cupsBought < 25 ? 1 : p[i]->cupsBought < 50 ? 2 : 3)
        {
            case 0:
                tier = "Bronze";
                break;
            case 1:
                tier = "Silver";
                break;
            case 2:
                tier = "Gold";
                break;
            default:
                tier = "Platinum";
        }
        printf("%s tier: %s\n", p[i]->customerName, tier);
    }

    for (i = 0; i < 2; i++)
    {
        printf("Enter new cups and price per cup for %s: ", p[i]->customerName);
        scanf("%d %f", &cups, &price);
        addCups(p[i], cups, price);
    }

    for (i = 0; i < 2; i++)
    {
        bonus = 0;
        while (p[i]->cupsBought / 10 > bonus)
        {
            bonus++;
            p[i]->cupsBought++;
        }
        printf("%s got %d bonus cups.\n", p[i]->customerName, bonus);
    }

    printCard(c1);
    printCard(c2);

    return 0;
}