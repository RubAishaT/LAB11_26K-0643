#include <stdio.h>
#include <ctype.h>

struct Address
{
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp
{
    int hour;
    int minute;
    int second;
};

struct PizzaOrder
{
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    printf("%-20s %-25s %-25s\n", "Field", "Order 1", "Order 2");
    printf("%-20s %-25d %-25d\n", "Order ID", a->orderID, b->orderID);
    printf("%-20s %-25s %-25s\n", "Customer", a->customerName, b->customerName);
    printf("%-20s %-25s %-25s\n", "Street", a->address.street, b->address.street);
    printf("%-20s %-25s %-25s\n", "City", a->address.city, b->address.city);
    printf("%-20s %-25s %-25s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-20s %02d:%02d:%02d%-15s %02d:%02d:%02d\n", "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second, "",
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-20s %02d:%02d:%02d%-15s %02d:%02d:%02d\n", "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second, "",
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-20s %-25c %-25c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
    printf("%-20s %-25.2f %-25.2f\n", "Price", a->price, b->price);
}

int main()
{
    struct PizzaOrder o[2];
    int i, k, valid, result, mins, secs1, secs2, maxIndex;

    for (i = 0; i < 2; i++)
    {
        printf("Enter details for order %d\n", i + 1);
        printf("Order ID: ");
        scanf("%d", &o[i].orderID);
        printf("Customer name: ");
        scanf(" %29[^\n]", o[i].customerName);
        printf("Street: ");
        scanf(" %39[^\n]", o[i].address.street);
        printf("City: ");
        scanf(" %29[^\n]", o[i].address.city);
        printf("Postal code: ");
        scanf(" %9s", o[i].address.postalCode);
        printf("Order time (hour minute second): ");
        scanf("%d %d %d", &o[i].orderTime.hour, &o[i].orderTime.minute, &o[i].orderTime.second);
        printf("Pizza size (S/M/L): ");
        scanf(" %c", &o[i].pizzaSize);
        printf("Price: ");
        scanf("%f", &o[i].price);
    }

    result = 0;
    for (i = 0; o[0].address.city[i] != '\0' || o[1].address.city[i] != '\0'; i++)
    {
        char c1 = tolower((unsigned char)o[0].address.city[i]);
        char c2 = tolower((unsigned char)o[1].address.city[i]);
        if (c1 != c2)
        {
            result = (c1 < c2) ? -1 : 1;
            break;
        }
    }

    if (result < 0)
        printf("%s comes first alphabetically.\n", o[0].address.city);
    else if (result > 0)
        printf("%s comes first alphabetically.\n", o[1].address.city);
    else
        printf("Both cities are the same.\n");

    k = 0;
    while (k < 2)
    {
        valid = 1;
        i = 0;
        while (o[k].address.postalCode[i] != '\0')
        {
            if (!isdigit((unsigned char)o[k].address.postalCode[i]))
                valid = 0;
            i++;
        }
        if (!valid)
            printf("Invalid postal code for order %d\n", k + 1);
        k++;
    }

    secs1 = o[0].orderTime.hour * 3600 + o[0].orderTime.minute * 60 + o[0].orderTime.second;
    secs2 = o[1].orderTime.hour * 3600 + o[1].orderTime.minute * 60 + o[1].orderTime.second;

    if (secs1 < secs2)
        printf("Order 1 was placed earlier.\n");
    else if (secs2 < secs1)
        printf("Order 2 was placed earlier.\n");
    else
        printf("Both orders were placed at the same time.\n");

    printf("Before swap: %s, %s\n", o[0].customerName, o[1].customerName);
    swapOrders(&o[0], &o[1]);
    printf("After swap: %s, %s\n", o[0].customerName, o[1].customerName);

    do
    {
        printf("Enter minutes to add (1-120): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 120);

    for (i = 0; i < 2; i++)
    {
        o[i].deliveryTime = o[i].orderTime;
        o[i].deliveryTime.minute += mins;
        while (o[i].deliveryTime.minute >= 60)
        {
            o[i].deliveryTime.minute -= 60;
            o[i].deliveryTime.hour++;
        }
        if (o[i].deliveryTime.hour >= 24)
        {
            o[i].deliveryTime.hour -= 24;
            printf("Next day delivery\n");
        }
    }

    printComparison(&o[0], &o[1]);

    maxIndex = 0;
    for (i = 1; i < 2; i++)
        if (o[i].price > o[maxIndex].price)
            maxIndex = i;

    if (o[0].price == o[1].price)
        printf("Both orders have the same price.\n");
    else
        printf("Order %d has the higher price. Difference: %.2f\n", maxIndex + 1,
               o[maxIndex].price - o[1 - maxIndex].price);

    return 0;
}