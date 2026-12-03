#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int day;
    int month;
    int year;
} Date;

typedef struct
{
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y)
{
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y))
        return 29;
    return days[m - 1];
}

void nextDay(Date *d)
{
    d->day++;
    if (d->day > daysInMonth(d->month, d->year))
    {
        d->day = 1;
        d->month++;
        if (d->month > 12)
        {
            d->month = 1;
            d->year++;
        }
    }
}

void calculateDueDate(Checkout *c)
{
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++)
        nextDay(&c->dueDate);
}

int dateCompare(Date a, Date b)
{
    if (a.year != b.year)
        return a.year - b.year;
    if (a.month != b.month)
        return a.month - b.month;
    return a.day - b.day;
}

int memberCount(Checkout *r, int n, const char *id)
{
    int i, count = 0;
    for (i = 0; i < n; i++)
        if (strcmp(r[i].memberID, id) == 0)
            count++;
    return count;
}

int main()
{
    Checkout *r, *temp, c;
    int n = 0, choice, i, j, found, late, fine, anyOverdue;
    char id[10], title[60];
    Date today, d;

    r = (Checkout *)malloc(sizeof(Checkout));
    if (r == NULL)
        return 1;

    do
    {
        printf("\n1. Check out a book\n2. Return a book\n3. List overdue books and fines\n");
        printf("4. Books checked out per member\n5. Display all checkouts\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Book title: ");
            scanf(" %59[^\n]", c.bookTitle);
            printf("Member ID: ");
            scanf(" %9s", c.memberID);
            printf("Checkout date (day month year): ");
            scanf("%d %d %d", &c.checkoutTime.day, &c.checkoutTime.month, &c.checkoutTime.year);
            printf("Return period in days: ");
            scanf("%d", &c.returnDueDays);

            if (memberCount(r, n, c.memberID) >= 3)
                printf("Error: member already has three books checked out.\n");
            else if (c.checkoutTime.month < 1 || c.checkoutTime.month > 12 || c.checkoutTime.day < 1 ||
                     c.checkoutTime.day > daysInMonth(c.checkoutTime.month, c.checkoutTime.year))
                printf("Invalid date.\n");
            else
            {
                temp = (Checkout *)realloc(r, (n + 1) * sizeof(Checkout));
                if (temp == NULL)
                    printf("Memory error.\n");
                else
                {
                    r = temp;
                    calculateDueDate(&c);
                    r[n] = c;
                    n++;
                    printf("Checked out. Due date: %02d/%02d/%04d\n", c.dueDate.day, c.dueDate.month, c.dueDate.year);
                }
            }
        }
        else if (choice == 2)
        {
            printf("Member ID: ");
            scanf(" %9s", id);
            printf("Book title: ");
            scanf(" %59[^\n]", title);
            found = -1;
            for (i = 0; i < n; i++)
                if (strcmp(r[i].memberID, id) == 0 && strcmp(r[i].bookTitle, title) == 0)
                    found = i;
            if (found == -1)
                printf("Record not found.\n");
            else
            {
                for (i = found; i < n - 1; i++)
                    r[i] = r[i + 1];
                n--;
                if (n > 0)
                {
                    temp = (Checkout *)realloc(r, n * sizeof(Checkout));
                    if (temp != NULL)
                        r = temp;
                }
                printf("Book returned.\n");
            }
        }
        else if (choice == 3)
        {
            printf("Enter today's date (day month year): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            anyOverdue = 0;
            for (i = 0; i < n; i++)
            {
                if (dateCompare(r[i].dueDate, today) < 0)
                {
                    d = r[i].dueDate;
                    late = 0;
                    while (dateCompare(d, today) < 0)
                    {
                        nextDay(&d);
                        late++;
                    }
                    fine = late * 20;
                    printf("%s (Member %s) due %02d/%02d/%04d, %d days late, fine Rs. %d\n", r[i].bookTitle,
                           r[i].memberID, r[i].dueDate.day, r[i].dueDate.month, r[i].dueDate.year, late, fine);
                    anyOverdue = 1;
                }
            }
            if (!anyOverdue)
                printf("No overdue books.\n");
        }
        else if (choice == 4)
        {
            for (i = 0; i < n; i++)
            {
                found = 0;
                for (j = 0; j < i; j++)
                    if (strcmp(r[i].memberID, r[j].memberID) == 0)
                        found = 1;
                if (!found)
                    printf("Member %s: %d book(s)\n", r[i].memberID, memberCount(r, n, r[i].memberID));
            }
            if (n == 0)
                printf("No books checked out.\n");
        }
        else if (choice == 5)
        {
            printf("%-30s %-10s %-12s %-12s\n", "Title", "Member", "Checkout", "Due Date");
            for (i = 0; i < n; i++)
                printf("%-30s %-10s %02d/%02d/%04d   %02d/%02d/%04d\n", r[i].bookTitle, r[i].memberID,
                       r[i].checkoutTime.day, r[i].checkoutTime.month, r[i].checkoutTime.year,
                       r[i].dueDate.day, r[i].dueDate.month, r[i].dueDate.year);
        }
    } while (choice != 0);

    free(r);

    return 0;
}