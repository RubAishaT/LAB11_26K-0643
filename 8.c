#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct
{
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

float hourlyRate[3] = {500, 800, 1500};
float dailyRate[3] = {8000, 12000, 20000};
int fleetSize[3] = {3, 2, 1};

int typeIndex(char t)
{
    if (t == 'E')
        return 0;
    if (t == 'S')
        return 1;
    if (t == 'L')
        return 2;
    return -1;
}

int getHours(const Rental *r)
{
    if (r->unit == 'D')
        return r->duration * 24;
    return r->duration;
}

void computeBill(const Rental *r, float *rate, float *base, float *discPct, float *discAmt, float *tax, float *total)
{
    int t = typeIndex(r->carType);
    int hours = getHours(r);

    if (r->unit == 'D')
        *rate = dailyRate[t];
    else
        *rate = hourlyRate[t];

    *base = *rate * r->duration;

    if (hours > 7 * 24)
        *discPct = 10;
    else if (hours > 3 * 24)
        *discPct = 5;
    else
        *discPct = 0;

    *discAmt = *base * (*discPct) / 100.0;
    *tax = (*base - *discAmt) * 0.16;
    *total = *base - *discAmt + *tax;
}

void report(Rental *rentals, int n)
{
    Rental *p, *maxP;
    int totalHours = 0, t;
    float revenue[3] = {0, 0, 0}, totalRevenue = 0;
    float rate, base, dp, da, tax, total;
    const char *names[3] = {"Economy", "Sedan", "Luxury"};

    if (n == 0)
    {
        printf("No rentals today.\n");
        return;
    }

    maxP = rentals;
    for (p = rentals; p < rentals + n; p++)
    {
        totalHours += getHours(p);
        if (getHours(p) > getHours(maxP))
            maxP = p;
        t = typeIndex(p->carType);
        revenue[t] += p->totalCost;
        totalRevenue += p->totalCost;
    }

    printf("\n------ Daily Summary ------\n");
    printf("Total rental time: %d hours\n", totalHours);
    printf("Highest rental duration: %d hours by %s\n", getHours(maxP), maxP->customerName);
    printf("Average rental duration: %.2f hours\n", (float)totalHours / n);
    printf("Total revenue: Rs. %.2f\n", totalRevenue);
    for (t = 0; t < 3; t++)
        printf("Revenue from %s: Rs. %.2f\n", names[t], revenue[t]);

    for (p = rentals; p < rentals + n; p++)
    {
        computeBill(p, &rate, &base, &dp, &da, &tax, &total);
        printf("\n------ Invoice ------\n");
        printf("Customer : %s\n", p->customerName);
        printf("Car type : %s\n", names[typeIndex(p->carType)]);
        printf("Duration : %d %s\n", p->duration, p->unit == 'D' ? "day(s)" : "hour(s)");
        printf("Rate     : Rs. %.2f per %s\n", rate, p->unit == 'D' ? "day" : "hour");
        printf("Subtotal : Rs. %.2f\n", base);
        printf("Discount : %.0f%% (Rs. %.2f)\n", dp, da);
        printf("Tax 16%%  : Rs. %.2f\n", tax);
        printf("Total    : Rs. %.2f\n", total);
    }
}

int main()
{
    Rental *rentals, *temp, *p, r;
    int n = 0, choice, t, used;
    float rate, base, dp, da, tax, total;

    rentals = (Rental *)malloc(sizeof(Rental));
    if (rentals == NULL)
        return 1;

    do
    {
        printf("\n1. Rent a car\n2. End of day report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Customer name: ");
            scanf(" %49[^\n]", r.customerName);
            printf("Car type (E/S/L): ");
            scanf(" %c", &r.carType);
            r.carType = toupper((unsigned char)r.carType);
            printf("Unit (H = hours, D = days): ");
            scanf(" %c", &r.unit);
            r.unit = toupper((unsigned char)r.unit);
            printf("Duration: ");
            scanf("%d", &r.duration);

            t = typeIndex(r.carType);
            if (t == -1 || (r.unit != 'H' && r.unit != 'D') || r.duration < 1)
            {
                printf("Invalid input.\n");
            }
            else
            {
                used = 0;
                for (p = rentals; p < rentals + n; p++)
                    if (p->carType == r.carType)
                        used++;

                if (used >= fleetSize[t])
                    printf("Rejected: no car of that type is available.\n");
                else
                {
                    computeBill(&r, &rate, &base, &dp, &da, &tax, &total);
                    r.totalCost = total;
                    temp = (Rental *)realloc(rentals, (n + 1) * sizeof(Rental));
                    if (temp == NULL)
                        printf("Memory error.\n");
                    else
                    {
                        rentals = temp;
                        rentals[n] = r;
                        n++;
                        printf("Rental recorded. Total payable: Rs. %.2f\n", total);
                    }
                }
            }
        }
        else if (choice == 2)
        {
            report(rentals, n);
        }
    } while (choice != 0);

    free(rentals);

    return 0;
}