#include <stdio.h>
#include <ctype.h>

#define N 5

typedef struct
{
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

int compareIgnoreCase(const char *a, const char *b)
{
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b))
    {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

void printRoster(Character *arr, int n)
{
    int i;
    printf("%-20s %-8s %-6s %-5s %-5s %-5s %-10s\n", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power");
    for (i = 0; i < n; i++)
        printf("%-20s %-8c %-6d %-5d %-5d %-5d %-10.2f\n", arr[i].name, arr[i].classType,
               arr[i].health, arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
}

void printCharacterCard(Character *c)
{
    printf("================================\n");
    printf("  Name   : %s\n", c->name);
    printf("  Class  : %c\n", c->classType);
    printf("  HP     : %d\n", c->health);
    printf("  ATK    : %d\n", c->attack);
    printf("  DEF    : %d\n", c->defense);
    printf("  SPD    : %d\n", c->speed);
    printf("  POWER  : %.2f\n", c->powerScore);
    printf("================================\n");
}

int main()
{
    Character arr[N];
    int i, j, dup, maxIndex;
    int warriors = 0, mages = 0, archers = 0;

    for (i = 0; i < N; i++)
    {
        do
        {
            dup = 0;
            printf("Enter name of character %d: ", i + 1);
            scanf(" %29[^\n]", arr[i].name);
            for (j = 0; j < i; j++)
                if (compareIgnoreCase(arr[i].name, arr[j].name) == 0)
                    dup = 1;
            if (dup)
                printf("Duplicate name. Enter again.\n");
        } while (dup);

        printf("Class (W/M/A): ");
        scanf(" %c", &arr[i].classType);
        arr[i].classType = toupper((unsigned char)arr[i].classType);
        printf("Health (100-1000): ");
        scanf("%d", &arr[i].health);
        printf("Attack (10-100): ");
        scanf("%d", &arr[i].attack);
        printf("Defense (10-100): ");
        scanf("%d", &arr[i].defense);
        printf("Speed (10-100): ");
        scanf("%d", &arr[i].speed);
    }

    for (i = 0; i < N; i++)
    {
        while (arr[i].health < 100 || arr[i].health > 1000)
        {
            printf("Invalid health for %s. Enter (100-1000): ", arr[i].name);
            scanf("%d", &arr[i].health);
        }
        while (arr[i].attack < 10 || arr[i].attack > 100)
        {
            printf("Invalid attack for %s. Enter (10-100): ", arr[i].name);
            scanf("%d", &arr[i].attack);
        }
        while (arr[i].defense < 10 || arr[i].defense > 100)
        {
            printf("Invalid defense for %s. Enter (10-100): ", arr[i].name);
            scanf("%d", &arr[i].defense);
        }
        while (arr[i].speed < 10 || arr[i].speed > 100)
        {
            printf("Invalid speed for %s. Enter (10-100): ", arr[i].name);
            scanf("%d", &arr[i].speed);
        }
    }

    for (i = 0; i < N; i++)
        arr[i].powerScore = arr[i].health * 0.3 + arr[i].attack * 0.3 + arr[i].defense * 0.2 + arr[i].speed * 0.2;

    maxIndex = 0;
    i = 1;
    while (i < N)
    {
        if (arr[i].powerScore > arr[maxIndex].powerScore)
            maxIndex = i;
        i++;
    }
    printf("Highest power: %s with score %.2f\n", arr[maxIndex].name, arr[maxIndex].powerScore);

    for (i = 0; i < N; i++)
    {
        if (arr[i].classType == 'W')
            warriors++;
        else if (arr[i].classType == 'M')
            mages++;
        else if (arr[i].classType == 'A')
            archers++;
    }
    printf("Warriors: %d, Mages: %d, Archers: %d\n", warriors, mages, archers);

    for (i = 0; i < N; i++)
        if (arr[i].powerScore > 700 && arr[i].attack > 80)
            printf("Warning: %s is overpowered!\n", arr[i].name);

    printRoster(arr, N);
    printCharacterCard(&arr[maxIndex]);

    return 0;
}