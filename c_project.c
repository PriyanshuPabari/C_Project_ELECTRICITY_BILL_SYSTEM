// Electricity Bill System Project

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int generateCustomerID()
{
    FILE *f = fopen("last_id.txt", "r");
    int id = 1000;

    if (f == NULL)
    {
        f = fopen("last_id.txt", "w");
        fprintf(f, "%d", id);
        fclose(f);
        return id;
    }

    fscanf(f, "%d", &id);
    fclose(f);

    id++;

    f = fopen("last_id.txt", "w");
    fprintf(f, "%d", id);
    fclose(f);

    return id;
}

float calculateAmount(int units)
{
    float amount;

    if (units <= 100)
        amount = units * 1.5;
    else if (units <= 300)
        amount = 100 * 1.5 + (units - 100) * 2.5;
    else
        amount = 100 * 1.5 + 200 * 2.5 + (units - 300) * 4.0;

    return amount;
}

void makeFilename(char filename[], int year, int month)
{
    sprintf(filename, "bills_%d_%d.txt", year, month);
}

void addBill()
{
    char name[50], filename[50];
    int month, year, units;

    printf("\nEnter Customer Name: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter Month (1-12): ");
    scanf("%d", &month);
    printf("Enter Year: ");
    scanf("%d", &year);
    printf("Enter Units Used: ");
    scanf("%d", &units);

    float amount = calculateAmount(units);
    int id = generateCustomerID();

    makeFilename(filename, year, month);

    FILE *f = fopen(filename, "a");
    fprintf(f, "%d,%s,%d,%d,%d,%.2f,UNPAID\n", id, name, month, year, units, amount);
    fclose(f);

    printf("\nBill Added Successfully!\n");
    printf("Customer ID: %d\nAmount: %.2f\n", id, amount);
}

void payBill()
{
    int id, month, year;
    char filename[50];

    printf("\nEnter Customer ID: ");
    scanf("%d", &id);
    printf("Enter Month and Year: ");
    scanf("%d %d", &month, &year);

    makeFilename(filename, year, month);

    FILE *f = fopen(filename, "r");
    if (f == NULL)
    {
        printf("No such bill file found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    char line[200];

    int found = 0;

    while (fgets(line, sizeof(line), f))
    {
        int fileID;
        char name[50], status[10];
        int m, y, units;
        float amount;

        sscanf(line, "%d,%[^,],%d,%d,%d,%f,%s",
               &fileID, name, &m, &y, &units, &amount, status);

        if (fileID == id)
        {
            found = 1;
            float late = amount * 0.02;
            float total = amount + late;

            printf("\nPayment Successful\n");
            printf("Late Fee: %.2f\n", late);
            printf("Total Paid: %.2f\n", total);

            fprintf(temp, "%d,%s,%d,%d,%d,%.2f,PAID\n",
                    fileID, name, m, y, units, amount);
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(f);
    fclose(temp);

    if (found)
    {
        remove(filename);
        rename("temp.txt", filename);
    }
    else
    {
        printf("Customer ID not found\n");
        remove("temp.txt");
    }
}

void viewHistory()
{
    int id;
    printf("\nEnter Customer ID: ");
    scanf("%d", &id);

    char filename[50], line[200];

    for (int y = 2020; y <= 2030; y++)
    {
        for (int m = 1; m <= 12; m++)
        {
            makeFilename(filename, y, m);

            FILE *f = fopen(filename, "r");
            if (!f)
                continue;

            while (fgets(line, sizeof(line), f))
            {
                int fileID;
                sscanf(line, "%d", &fileID);

                if (fileID == id)
                {
                    printf("%s: %s", filename, line);
                }
            }

            fclose(f);
        }
    }
}

void searchByName()
{
    char name[50], nameInFile[50], filename[50], line[200];

    printf("\nEnter Customer Name: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int y = 2020; y <= 2030; y++)
    {
        for (int m = 1; m <= 12; m++)
        {
            makeFilename(filename, y, m);

            FILE *f = fopen(filename, "r");
            if (!f)
                continue;

            while (fgets(line, sizeof(line), f))
            {
                int id, month, year, units;
                float amount;
                char status[10];

                sscanf(line, "%d, %[^,],%d,%d,%d,%f,%s",
                       &id, nameInFile, &month, &year, &units, &amount, status);

                if (strcmp(name, nameInFile) == 0)
                {
                    printf("%s: %s", filename, line);
                }
            }

            fclose(f);
        }
    }
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n--- Electricity Bill System ---\n");
        printf("1. Add Bill\n");
        printf("2. Pay Bill\n");
        printf("3. View Bill History\n");
        printf("4. Search Bill by Name\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            addBill();
        else if (choice == 2)
            payBill();
        else if (choice == 3)
            viewHistory();
        else if (choice == 4)
            searchByName();
        else if (choice == 5)
            break;
        else
            printf("Invalid choice\n");
    }

    return 0;
}