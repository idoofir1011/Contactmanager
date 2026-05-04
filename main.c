#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME 50
#define MAX_PHONE 30

FILE *fp;

typedef struct Contact
{
    char name[MAX_NAME];
    char phone_number[MAX_PHONE];
    struct Contact *next;
} Contact;

void LoadFromFile(Contact **head)
{
    FILE *fp = fopen("contact.json", "r");

    if (fp == NULL)
    {
        return;
    }

    char line[200];
    Contact *NewNode = NULL;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *namepos = strstr(line, "\"name\": \"");
        if (namepos != NULL)
        {
            NewNode = (Contact *)malloc(sizeof(Contact));
            if (NewNode == NULL)
            {
                break;
            }
            sscanf(namepos, "\"name\": \"%[^\"]\"", NewNode->name);
        }
        char *phonepos = strstr(line, "\"phone\": \"");
        if (phonepos != NULL && NewNode != NULL)
        {
            sscanf(phonepos, "\"phone\": \"%[^\"]\"", NewNode->phone_number);
            NewNode->next = *head;
            *head = NewNode;
        }
    }
    fclose(fp);
}
void AddContact(Contact **head)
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
    NewNode->name[strcspn(NewNode->name, "\n")] = '\0';

    // Get new phone number from user
    printf("Enter phone number: ");
    fgets(NewNode->phone_number, MAX_PHONE, stdin);
    NewNode->phone_number[strcspn(NewNode->phone_number, "\n")] = '\0';

    // Changes the head of the linked list
    NewNode->next = *head;
    *head = NewNode;
}

void SaveAndExit(Contact *head)
{
    FILE *fp = fopen("contacts.json", "w");
    if (fp == NULL)
    {
        printf("Sorry, could not open the file.\n");
        return;
    }
    fprintf(fp, "[\n");
    Contact *current = head;

    while (current != NULL)
    {
        fprintf(fp, "  {\n");
        fprintf(fp, "    \"name\": %s\", \n", current->name);
        fprintf(fp, "    \"phone\": %s\", \n", current->phone_number);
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
    fprintf(fp, "]\n");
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

int main()
{
    Contact *head = NULL;
    int choice = 0;
    LoadFromFile(&head);

    while (choice != 3)
    {
        printf("1.Add new contact:\n");
        printf("2.Display all contacts\n");
        printf("3.Save and exit program\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        if (choice == 1)
        {
            AddContact(&head);
        }
        else if (choice == 2)
        {
            DisplayAllContact(head);
        }
        else if (choice == 3)
        {
            SaveAndExit(head);
        }
    }

    return 0;
}