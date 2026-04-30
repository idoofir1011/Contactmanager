#include<stdio.h>
#include<stdbool.h>
#include<string.h>

#define MAX_NAME 50
#define MAX_PHONE 30

FILE *fp;
typedef struct 
{
    char name[MAX_NAME];
    char phone_number[MAX_PHONE];
} Contact;



void addContact(){
    Contact c;
    printf("Enter name:");
    getchar();
    fgets(c.name, MAX_NAME, stdin);
    c.name[strcspn(c.name, "\n")] = '\0';
    printf("Enter phone number:");
    fgets(c.phone_number, MAX_PHONE, stdin);
    c.phone_number[strcspn(c.phone_number, "\n")] = '\0';

    FILE *fp = fopen("contacts.json", "r+");
    if(fp==NULL){
        printf("Error: problem opening the file.");
        return;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp)== 0)
    {
        fprintf(fp, "[\n");
    }
        else
        {
            fseek(fp, -1, SEEK_END);
            fprintf(fp, ",\n");
        }
        
    fprintf(fp, "{\n  \"name\": \"%s\",\n  \"phone\": \"%s\"\n}\n", c.name, c.phone_number);
    fclose(fp);
    printf("Contact has been added successfully");
        
}

void DisplayAllContact();
void SaveAndExit(){
    FILE *fp = fopen("contacts.json", "a");
    if(fp==NULL){
        printf("Error: problem opening the file.");
        return;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp)== 0)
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