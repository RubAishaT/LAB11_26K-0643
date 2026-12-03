#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int hour;
    int minute;
    float temperature;
} Reading;

void summary(Reading *r, int n, float high, float low)
{
    int i, maxI = 0, minI = 0, countHigh = 0, countLow = 0;
    int cur = 0, best = 0, bestEnd = 0, bestStart;
    float sum = 0, diff;

    if (n == 0)
    {
        printf("No readings available.\n");
        return;
    }

    printf("\n------ Summary Report ------\n");
    printf("%-5s %-8s %-10s\n", "No.", "Time", "Temp (C)");
    for (i = 0; i < n; i++)
        printf("%-5d %02d:%02d    %-10.2f\n", i + 1, r[i].hour, r[i].minute, r[i].temperature);

    for (i = 0; i < n; i++)
    {
        sum += r[i].temperature;
        if (r[i].temperature > r[maxI].temperature)
            maxI = i;
        if (r[i].temperature < r[minI].temperature)
            minI = i;
        if (r[i].temperature > high)
            countHigh++;
        if (r[i].temperature < low)
            countLow++;
    }

    printf("Highest: %.2f C at %02d:%02d\n", r[maxI].temperature, r[maxI].hour, r[maxI].minute);
    printf("Lowest: %.2f C at %02d:%02d\n", r[minI].temperature, r[minI].hour, r[minI].minute);
    printf("Readings above high threshold: %d\n", countHigh);
    printf("Readings below low threshold: %d\n", countLow);
    printf("Average temperature: %.2f C\n", sum / n);
    printf("Temperature range: %.2f C\n", r[maxI].temperature - r[minI].temperature);

    for (i = 1; i < n; i++)
    {
        diff = r[i].temperature - r[i - 1].temperature;
        if (diff < 0)
            diff = -diff;
        if (diff > 5)
            printf("Sudden change of %.2f C between %02d:%02d and %02d:%02d\n", diff,
                   r[i - 1].hour, r[i - 1].minute, r[i].hour, r[i].minute);
    }

    for (i = 0; i < n; i++)
    {
        if (r[i].temperature > high)
        {
            cur++;
            if (cur > best)
            {
                best = cur;
                bestEnd = i;
            }
        }
        else
            cur = 0;
    }

    if (best == 0)
        printf("No alert period found.\n");
    else
    {
        bestStart = bestEnd - best + 1;
        printf("Longest alert period: %d readings from %02d:%02d to %02d:%02d\n", best,
               r[bestStart].hour, r[bestStart].minute, r[bestEnd].hour, r[bestEnd].minute);
    }
}

int main()
{
    Reading *r, *temp;
    int n = 0, choice, h, m, idx, i;
    float t, high, low;

    r = (Reading *)malloc(sizeof(Reading));
    if (r == NULL)
        return 1;

    printf("Enter high alert threshold: ");
    scanf("%f", &high);
    printf("Enter low alert threshold: ");
    scanf("%f", &low);

    do
    {
        printf("\n1. Add reading\n2. Delete reading\n3. Display summary\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter hour, minute and temperature: ");
            scanf("%d %d %f", &h, &m, &t);
            if (h < 0 || h > 23 || m < 0 || m > 59)
                printf("Invalid time.\n");
            else if (n > 0 && (h < r[n - 1].hour || (h == r[n - 1].hour && m < r[n - 1].minute)))
                printf("Rejected: time is earlier than the previous reading.\n");
            else
            {
                temp = (Reading *)realloc(r, (n + 1) * sizeof(Reading));
                if (temp == NULL)
                    printf("Memory error.\n");
                else
                {
                    r = temp;
                    r[n].hour = h;
                    r[n].minute = m;
                    r[n].temperature = t;
                    n++;
                    printf("Reading added.\n");
                }
            }
        }
        else if (choice == 2)
        {
            printf("Enter reading number to delete (1-%d): ", n);
            scanf("%d", &idx);
            if (idx < 1 || idx > n)
                printf("Invalid reading number.\n");
            else
            {
                for (i = idx - 1; i < n - 1; i++)
                    r[i] = r[i + 1];
                n--;
                if (n > 0)
                {
                    temp = (Reading *)realloc(r, n * sizeof(Reading));
                    if (temp != NULL)
                        r = temp;
                }
                printf("Reading deleted.\n");
            }
        }
        else if (choice == 3)
        {
            summary(r, n, high, low);
        }
    } while (choice != 0);

    summary(r, n, high, low);
    free(r);

    return 0;
}