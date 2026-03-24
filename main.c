#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient
{
    int patientID;
    char name[50];
    int age;
    char phone[15];
};

struct Visit
{
    int patientID;
    char date[20];
    char diagnosis[100];
    char prescription[100];
};

void registerPatient();
void addVisit();
void searchPatient();
void showVisitHistory();
void countVisits();
void frequentVisitors();

int main()
{
    setbuf(stdout, NULL);
    int choice;

    while (1)
    {
        printf("\n===== Hospital Patient Registration System =====\n");
        printf("1. Register Patient\n");
        printf("2. Add Visit Record\n");
        printf("3. Search Patient\n");
        printf("4. Show Visit History\n");
        printf("5. Count Visits per Patient\n");
        printf("6. Show Frequent Visitors\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                registerPatient();
                break;

            case 2:
                addVisit();
                break;

            case 3:
                searchPatient();
                break;

            case 4:
                showVisitHistory();
                break;

            case 5:
                countVisits();
                break;

            case 6:
                frequentVisitors();
                break;

            case 7:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice! Please enter a valid option.\n");
        }
    }

    return 0;
}

void registerPatient()
{
    struct Patient p;
    FILE *fp;

    fp = fopen("patients.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &p.patientID);

    printf("Enter Name: ");
    scanf("%s", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    if (p.age <= 0)
    {
        printf("Invalid age entered.\n");
        fclose(fp);
        return;
    }

    printf("Enter Phone Number: ");
    scanf("%s", p.phone);

    fprintf(fp, "%d %s %d %s\n", p.patientID, p.name, p.age, p.phone);

    fclose(fp);

    printf("Patient registered successfully.\n");
}

void addVisit()
{
    struct Visit v;
    FILE *fp;

    fp = fopen("visits.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &v.patientID);

    printf("Enter Visit Date: ");
    scanf("%s", v.date);

    printf("Enter Diagnosis: ");
    scanf("%s", v.diagnosis);

    printf("Enter Prescription: ");
    scanf("%s", v.prescription);

    fprintf(fp, "%d %s %s %s\n", v.patientID, v.date, v.diagnosis, v.prescription);

    fclose(fp);

    printf("Visit record added successfully.\n");
}

void searchPatient()
{
    struct Patient p;
    FILE *fp;
    int id, found = 0;

    fp = fopen("patients.txt", "r");

    if (fp == NULL)
    {
        printf("Patient file not found.\n");
        return;
    }

    printf("Enter Patient ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %s", &p.patientID, p.name, &p.age, p.phone) != EOF)
    {
        if (p.patientID == id)
        {
            printf("\nPatient Details:\n");
            printf("ID: %d\n", p.patientID);
            printf("Name: %s\n", p.name);
            printf("Age: %d\n", p.age);
            printf("Phone: %s\n", p.phone);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Patient not found.\n");
    }

    fclose(fp);
}

void showVisitHistory()
{
    struct Visit v;
    FILE *fp;
    int id, found = 0;

    fp = fopen("visits.txt", "r");

    if (fp == NULL)
    {
        printf("Visit file not found.\n");
        return;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    printf("\nVisit History:\n");

    while (fscanf(fp, "%d %s %s %s", &v.patientID, v.date, v.diagnosis, v.prescription) != EOF)
    {
        if (v.patientID == id)
        {
            printf("Date: %s | Diagnosis: %s | Prescription: %s\n", v.date, v.diagnosis, v.prescription);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No visit records found for this patient.\n");
    }

    fclose(fp);
}

void countVisits()
{
    struct Visit v;
    FILE *fp;
    int id, count = 0;

    fp = fopen("visits.txt", "r");

    if (fp == NULL)
    {
        printf("Visit file not found.\n");
        return;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %s %s", &v.patientID, v.date, v.diagnosis, v.prescription) != EOF)
    {
        if (v.patientID == id)
        {
            count++;
        }
    }

    printf("Total visits for Patient ID %d: %d\n", id, count);

    fclose(fp);
}

void frequentVisitors()
{
    struct Visit v;
    FILE *fp;
    int ids[100], count[100];
    int total = 0, i;

    fp = fopen("visits.txt", "r");

    if (fp == NULL)
    {
        printf("Visit file not found.\n");
        return;
    }

    while (fscanf(fp, "%d %s %s %s", &v.patientID, v.date, v.diagnosis, v.prescription) != EOF)
    {
        int found = 0;

        for (i = 0; i < total; i++)
        {
            if (ids[i] == v.patientID)
            {
                count[i]++;
                found = 1;
                break;
            }
        }

        if (!found)
        {
            ids[total] = v.patientID;
            count[total] = 1;
            total++;
        }
    }

    printf("\nFrequent Visitors (more than 3 visits):\n");

    for (i = 0; i < total; i++)
    {
        if (count[i] > 3)
        {
            printf("Patient ID: %d | Visits: %d\n", ids[i], count[i]);
        }
    }

    fclose(fp);
}