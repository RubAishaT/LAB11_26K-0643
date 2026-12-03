#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int totalEntries(Gate *g, int n)
{
    int i, s = 0;
    for (i = 0; i < n; i++)
        s += g[i].entries;
    return s;
}

int totalExits(Gate *g, int n)
{
    int i, s = 0;
    for (i = 0; i < n; i++)
        s += g[i].exits;
    return s;
}

int findGate(Gate *g, int n, int id)
{
    int i;
    for (i = 0; i < n; i++)
        if (g[i].gateID == id)
            return i;
    return -1;
}

void report(Gate *g, int n)
{
    Gate *sorted, t;
    int i, j, te, tx;
    float share;

    if (n == 0)
    {
        printf("No gates available.\n");
        return;
    }

    sorted = (Gate *)malloc(n * sizeof(Gate));
    if (sorted == NULL)
        return;
    for (i = 0; i < n; i++)
        sorted[i] = g[i];

    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (sorted[j].entries < sorted[j + 1].entries)
            {
                t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }

    te = totalEntries(g, n);
    tx = totalExits(g, n);

    printf("\n%-8s %-10s %-8s %-10s %-8s\n", "Gate", "Entries", "Exits", "Share", "Status");
    for (i = 0; i < n; i++)
    {
        if (te > 0)
            share = sorted[i].entries * 100.0 / te;
        else
            share = 0;
        printf("%-8d %-10d %-8d %-9.2f%% %-8s\n", sorted[i].gateID, sorted[i].entries, sorted[i].exits, share,
               sorted[i].isOpen ? "Open" : "Closed");
    }

    printf("Total attendees: %d\n", te);
    printf("Currently inside: %d\n", te - tx);
    printf("Gate with highest attendance: Gate %d (%d entries)\n", sorted[0].gateID, sorted[0].entries);

    free(sorted);
}

int main()
{
    Gate *gates, *temp;
    int n, capacity, choice, id, idx, count, inside, i;

    do
    {
        printf("Enter initial number of gates: ");
        scanf("%d", &n);
    } while (n < 1);

    do
    {
        printf("Enter maximum venue capacity: ");
        scanf("%d", &capacity);
    } while (capacity < 1);

    gates = (Gate *)malloc(n * sizeof(Gate));
    if (gates == NULL)
        return 1;

    for (i = 0; i < n; i++)
    {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do
    {
        printf("\n1. Add gate\n2. Record entries\n3. Record exits\n4. Close gate\n5. Display report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            temp = (Gate *)realloc(gates, (n + 1) * sizeof(Gate));
            if (temp == NULL)
                printf("Memory error.\n");
            else
            {
                gates = temp;
                gates[n].gateID = n + 1;
                gates[n].entries = 0;
                gates[n].exits = 0;
                gates[n].isOpen = 1;
                n++;
                printf("Gate %d added.\n", n);
            }
        }
        else if (choice == 2)
        {
            printf("Enter gate ID and number of people entering: ");
            scanf("%d %d", &id, &count);
            idx = findGate(gates, n, id);
            inside = totalEntries(gates, n) - totalExits(gates, n);
            if (idx == -1 || count < 1)
                printf("Invalid gate or count.\n");
            else if (!gates[idx].isOpen)
                printf("Rejected: gate is closed.\n");
            else if (inside + count > capacity)
                printf("Rejected: venue capacity would be exceeded.\n");
            else
            {
                gates[idx].entries += count;
                inside += count;
                printf("Entries recorded. People inside: %d\n", inside);
                if (inside * 10 >= capacity * 9)
                    printf("Warning: venue has reached 90%% of its capacity!\n");
            }
        }
        else if (choice == 3)
        {
            printf("Enter gate ID and number of people exiting: ");
            scanf("%d %d", &id, &count);
            idx = findGate(gates, n, id);
            inside = totalEntries(gates, n) - totalExits(gates, n);
            if (idx == -1 || count < 1)
                printf("Invalid gate or count.\n");
            else if (count > inside)
                printf("Rejected: exits cannot be greater than the number of people inside.\n");
            else
            {
                gates[idx].exits += count;
                printf("Exits recorded. People inside: %d\n", inside - count);
            }
        }
        else if (choice == 4)
        {
            printf("Enter gate ID to close: ");
            scanf("%d", &id);
            idx = findGate(gates, n, id);
            if (idx == -1)
                printf("Gate not found.\n");
            else
            {
                gates[idx].isOpen = 0;
                printf("Gate %d closed.\n", id);
            }
        }
        else if (choice == 5)
        {
            report(gates, n);
        }
    } while (choice != 0);

    report(gates, n);
    free(gates);

    return 0;
}