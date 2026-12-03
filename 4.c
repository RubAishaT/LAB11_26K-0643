#include <stdio.h>

#define N 3

typedef struct
{
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d)
{
    if (d->isOn)
    {
        d->isOn = 0;
        d->level = 0;
    }
    else
    {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel)
{
    if (newLevel < 0 || newLevel > 5)
    {
        printf("Rejected: level must be between 0 and 5.\n");
        return;
    }
    if (!d->isOn)
    {
        printf("Rejected: device is OFF. Turn it ON first.\n");
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours)
{
    if (d->isOn)
        return d->powerRating * hours * (d->level / 5.0);
    return 0;
}

void updateHours(Device *d, float hours)
{
    if (d->isOn)
        d->hoursUsed += hours;
}

void printDeviceStatus(Device *d)
{
    const char *typeName;
    if (d->deviceType == 'L')
        typeName = "Light";
    else if (d->deviceType == 'F')
        typeName = "Fan";
    else
        typeName = "AC";

    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n", d->deviceName, typeName,
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n)
{
    Device *p = devices;
    while (p < devices + n)
    {
        p->isOn = 0;
        p->level = 0;
        p++;
    }
}

int main()
{
    Device devices[N];
    Device *ptr, *maxPtr, *hoursPtr;
    int i, idx, newLevel, onCount = 0;
    float hours, usage, maxUsage = -1, totalUsage = 0;

    for (i = 0; i < N; i++)
    {
        printf("Enter details of device %d\n", i + 1);
        printf("Name: ");
        scanf(" %29[^\n]", devices[i].deviceName);
        printf("Type (L/F/C): ");
        scanf(" %c", &devices[i].deviceType);
        printf("Power rating (W): ");
        scanf("%f", &devices[i].powerRating);
        printf("Is ON (1/0): ");
        scanf("%d", &devices[i].isOn);
        printf("Level (0-5): ");
        scanf("%d", &devices[i].level);
        printf("Hours used: ");
        scanf("%f", &devices[i].hoursUsed);
    }

    printf("Enter device number to toggle (1-%d): ", N);
    scanf("%d", &idx);
    if (idx >= 1 && idx <= N)
        toggleDevice(&devices[idx - 1]);

    printf("Enter device number and new level: ");
    scanf("%d %d", &idx, &newLevel);
    if (idx >= 1 && idx <= N)
        setLevel(&devices[idx - 1], newLevel);

    printf("Enter hours to add to all ON devices: ");
    scanf("%f", &hours);
    for (ptr = devices; ptr < devices + N; ptr++)
        updateHours(ptr, hours);

    maxPtr = devices;
    for (i = 0; i < N; i++)
    {
        ptr = &devices[i];
        if (ptr->isOn)
            onCount++;
        usage = calculatePowerUsage(ptr, ptr->hoursUsed);
        totalUsage += usage;
        if (usage > maxUsage)
        {
            maxUsage = usage;
            maxPtr = ptr;
        }
    }

    printf("Devices ON: %d\n", onCount);
    printf("Most power consuming device: %s (%.2f Wh)\n", maxPtr->deviceName, maxUsage);
    printf("Total power consumption: %.2f Wh\n", totalUsage);

    for (i = 0; i < N; i++)
        printDeviceStatus(&devices[i]);

    hoursPtr = devices;
    for (i = 1; i < N; i++)
        if ((devices + i)->hoursUsed > hoursPtr->hoursUsed)
            hoursPtr = devices + i;

    printf("Highest hours used: %s (%.1f hrs)\n", hoursPtr->deviceName, hoursPtr->hoursUsed);
    if (hoursPtr->hoursUsed > 8)
        printf("Warning: %s has exceeded 8 hours of use!\n", hoursPtr->deviceName);

    printf("Total daily energy cost: Rs. %.2f\n", totalUsage / 1000.0 * 15);

    masterOff(devices, N);
    printf("After master off:\n");
    for (i = 0; i < N; i++)
        printDeviceStatus(&devices[i]);

    return 0;
}