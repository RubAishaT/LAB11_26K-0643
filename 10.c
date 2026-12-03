#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct
{
    int month;
    int year;
} Date;

typedef struct
{
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int compareIgnoreCase(const char *a, const char *b)
{
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b))
    {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int findMedicine(Medicine *m, int n, const char *name)
{
    int i;
    for (i = 0; i < n; i++)
        if (compareIgnoreCase(m[i].medicineName, name) == 0)
            return i;
    return -1;
}

void printMedicine(Medicine *m)
{
    printf("%-20s Qty: %-6d Price: %-8.2f Reorder: %-5d Expiry: %02d/%d\n", m->medicineName,
           m->quantityAvailable, m->unitPrice, m->reorderLevel, m->expiry.month, m->expiry.year);
}

void displayAll(Medicine *m, int n)
{
    int i;
    if (n == 0)
    {
        printf("Inventory is empty.\n");
        return;
    }
    for (i = 0; i < n; i++)
        printMedicine(&m[i]);
}

int main()
{
    Medicine *m, *temp, newMed;
    int n = 0, choice, i, idx, qty, cm, cy, diff, found, maxI;
    float total, bill;
    char name[40];

    m = (Medicine *)malloc(sizeof(Medicine));
    if (m == NULL)
        return 1;

    do
    {
        printf("\n1. Add medicine\n2. Remove medicine\n3. Total inventory value\n4. Low-stock alerts\n");
        printf("5. Sell\n6. Restock\n7. Expiry check\n8. Highest stock value\n9. Search\n10. Display inventory\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Medicine name: ");
            scanf(" %39[^\n]", newMed.medicineName);
            printf("Quantity: ");
            scanf("%d", &newMed.quantityAvailable);
            printf("Unit price: ");
            scanf("%f", &newMed.unitPrice);
            printf("Reorder level: ");
            scanf("%d", &newMed.reorderLevel);
            printf("Expiry (month year): ");
            scanf("%d %d", &newMed.expiry.month, &newMed.expiry.year);

            if (findMedicine(m, n, newMed.medicineName) != -1)
                printf("Duplicate medicine name rejected.\n");
            else if (newMed.expiry.month < 1 || newMed.expiry.month > 12 || newMed.quantityAvailable < 0)
                printf("Invalid input.\n");
            else
            {
                temp = (Medicine *)realloc(m, (n + 1) * sizeof(Medicine));
                if (temp == NULL)
                    printf("Memory error.\n");
                else
                {
                    m = temp;
                    m[n] = newMed;
                    n++;
                    printf("Medicine added.\n");
                }
            }
        }
        else if (choice == 2)
        {
            printf("Enter medicine name to remove: ");
            scanf(" %39[^\n]", name);
            idx = findMedicine(m, n, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else
            {
                for (i = idx; i < n - 1; i++)
                    m[i] = m[i + 1];
                n--;
                if (n > 0)
                {
                    temp = (Medicine *)realloc(m, n * sizeof(Medicine));
                    if (temp != NULL)
                        m = temp;
                }
                printf("Medicine removed.\n");
            }
        }
        else if (choice == 3)
        {
            total = 0;
            for (i = 0; i < n; i++)
                total += m[i].quantityAvailable * m[i].unitPrice;
            printf("Total inventory value: Rs. %.2f\n", total);
        }
        else if (choice == 4)
        {
            found = 0;
            for (i = 0; i < n; i++)
                if (m[i].quantityAvailable < m[i].reorderLevel)
                {
                    printf("Low stock: %s (Qty %d, Reorder level %d)\n", m[i].medicineName,
                           m[i].quantityAvailable, m[i].reorderLevel);
                    found = 1;
                }
            if (!found)
                printf("No low-stock medicines.\n");
        }
        else if (choice == 5)
        {
            printf("Enter medicine name and quantity to sell: ");
            scanf(" %39[^\n]", name);
            scanf("%d", &qty);
            idx = findMedicine(m, n, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else if (qty < 1)
                printf("Invalid quantity.\n");
            else if (qty > m[idx].quantityAvailable)
                printf("Rejected: only %d units available.\n", m[idx].quantityAvailable);
            else
            {
                m[idx].quantityAvailable -= qty;
                bill = qty * m[idx].unitPrice;
                printf("Sold %d units of %s. Bill amount: Rs. %.2f\n", qty, m[idx].medicineName, bill);
            }
        }
        else if (choice == 6)
        {
            printf("Enter medicine name and quantity to add: ");
            scanf(" %39[^\n]", name);
            scanf("%d", &qty);
            idx = findMedicine(m, n, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else if (qty < 1)
                printf("Invalid quantity.\n");
            else
            {
                m[idx].quantityAvailable += qty;
                printf("New quantity of %s: %d\n", m[idx].medicineName, m[idx].quantityAvailable);
            }
        }
        else if (choice == 7)
        {
            printf("Enter current month and year: ");
            scanf("%d %d", &cm, &cy);
            found = 0;
            for (i = 0; i < n; i++)
            {
                diff = (m[i].expiry.year - cy) * 12 + (m[i].expiry.month - cm);
                if (diff < 0)
                {
                    printf("EXPIRED: %s (%02d/%d)\n", m[i].medicineName, m[i].expiry.month, m[i].expiry.year);
                    found = 1;
                }
                else if (diff <= 3)
                {
                    printf("Expiring soon: %s (%02d/%d)\n", m[i].medicineName, m[i].expiry.month, m[i].expiry.year);
                    found = 1;
                }
            }
            if (!found)
                printf("No expired or soon-to-expire medicines.\n");
        }
        else if (choice == 8)
        {
            if (n == 0)
                printf("Inventory is empty.\n");
            else
            {
                maxI = 0;
                for (i = 1; i < n; i++)
                    if (m[i].quantityAvailable * m[i].unitPrice > m[maxI].quantityAvailable * m[maxI].unitPrice)
                        maxI = i;
                printf("Highest stock value: %s (Rs. %.2f)\n", m[maxI].medicineName,
                       m[maxI].quantityAvailable * m[maxI].unitPrice);
            }
        }
        else if (choice == 9)
        {
            printf("Enter medicine name to search: ");
            scanf(" %39[^\n]", name);
            idx = findMedicine(m, n, name);
            if (idx == -1)
                printf("Medicine not found.\n");
            else
                printMedicine(&m[idx]);
        }
        else if (choice == 10)
        {
            displayAll(m, n);
        }
    } while (choice != 0);

    printf("\nFinal inventory:\n");
    displayAll(m, n);
    free(m);

    return 0;
}