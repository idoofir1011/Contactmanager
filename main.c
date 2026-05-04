#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME 50
#define MAX_PHONE 30

FILE *fp;

typedef struct
{
    char name[MAX_NAME];
    char phone_number[MAX_PHONE];
    struct Contact *next;
} Contact;

void addContact(Contact **head)
{
    Contact *NewNode = (Contact *)malloc(sizeof(Contact));
    if (NewNode == NULL)
    {
        printf("Error: memory failure!\n");
        return;
    }
    // Get a new name from user
    printf("Enter name: ");
    getchar();
    fgets(NewNode->name, MAX_NAME, stdin);
    NewNode->name[strspn(NewNode->name, "\n")] = '\0 ';

    // Get new phone number from user
    printf("Enter phone number: ");
    getchar();
    fgets(NewNode->phone_number, MAX_PHONE, stdin);
    NewNode->phone_number[strspn(NewNode->phone_number, "\n")] = '\0 ';

    // Changes the head of the linked list
    NewNode->next = *head;
    *head = NewNode;
}

void SaveAndExit(Contact *head)
{
    FILE *fp = fopen("contacts.json", "w");
    if (fp = NULL)
    {
        printf("Sorry, could not open the file.\n");
        return;
    }
    fprintf(fp, "[\n");
    Contact *current = head;

    while (current->next != NULL)
    {
        fprintf(fp, "  {\n");
        fprintf(fp, "    \"name\": \%s\", \n", current->name);
        fprintf(fp, "    \"phone\": \%s\", \n", current->phone_number);
        fprintf(fp, " }");
        if (current->next != NULL)
        {
            fprintf(fp, ",\n");
        }
        else
        {
            fprintf(fp, "\n");
        }
        current = current->next;
    }
    fprintf(fp, "[\n");
    fclose(fp);
    printf("All contacts saved to contacts.json");
}

void DisplayAllContact(Contact *head)
{
    Contact *current = head;

    if (current == NULL)
    {
        printf("the contact list is empty.\n");
    }
    printf("\n------CONTACT LIST------\n");

    while (current != NULL)
    {
        printf("Name:%s, Phone number: %s\n", current->name, current->phone_number);
        current = current->next;
    }
}

void SaveAndExit()
{
    FILE *fp = fopen("contacts.json", "a");
    if (fp == NULL)
    {
        printf("Error: problem opening the file.");
        return;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
    {
        fprintf(fp, "[]\n");
    }
    else
    {
        fprintf(fp, "]\n");
    }
    fclose(fp);
}

int main()
{
    int choice = 0;

    while (choice != 3)
    {
        printf("1.Add new contact: ");
        printf("2.delete contact");
        printf("3.Save and exit program");

        scanf("%d", &choice);
        if (choice == 1)
        {
            addContact();
        }
        else if (choice == 3)
        {
            SaveAndExit();
        }
    }

    return 0;
}