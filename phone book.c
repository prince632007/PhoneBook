#include <stdio.h>
#include <string.h>
FILE *fp;
void addContact() 
{
    char name[30], phone[15];
    fp = fopen("phonebook.txt", "a");
    if (fp == NULL) 
    {
        printf("Error opening file!\n");
        return;
    }
    printf("\nEnter Name: ");
    scanf("%s",&name);
    printf("Enter Phone Number: ");
    scanf("%s",&phone);
    fprintf(fp, "%s %s\n",name,phone);
    fclose(fp);
    printf("Contact added successfully!\n");
}
void updateContact() 
{
    char name[30], phone[15];
    char target[30];
    int found = 0;
    FILE *fp = fopen("phonebook.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) 
    {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter the name of the contact to update: ");
    scanf(" %s", target);
    while (fscanf(fp, "%s %s", name, phone) != EOF) 
    {
        if (strcmp(name, target) == 0) 
        {
            printf("Enter new name: ");
            scanf(" %s",&name);
            printf("Enter new phone: ");
            scanf("%s",&phone);
            found = 1;
        }
        fprintf(temp, "%s %s\n", name, phone);
    }
    fclose(fp);
    fclose(temp);
    remove("phonebook.txt");
    rename("temp.txt", "phonebook.txt");
    if (found==1)
        printf("Contact updated successfully!\n");
    else
        printf("Contact not found.\n");
}
void deleteContact() 
{
    char name[30], phone[15];
    char target[30];
    int found = 0;
    FILE *fp = fopen("phonebook.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) 
    {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter the name of the contact to Delete: ");
    scanf(" %s", target);
    while (fscanf(fp, "%s %s", name, phone) != EOF) 
    {
        if (strcmp(name, target) != 0) 
        {
            fprintf(temp, "%s %s\n", name, phone);
            
        }
        else
        {
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);
    remove("phonebook.txt");
    rename("temp.txt", "phonebook.txt");
    if (found==1)
        printf("Contact Deleted successfully!\n");
    else
        printf("Contact not found.\n");
}
void displayContacts() 
{
    char name[30], phone[15];
    fp = fopen("phonebook.txt", "r");
    if (fp == NULL) 
    {
        printf("No contacts found.\n");
        return;
    }
    printf("\n--- Phone Book ---\n");
    while (fscanf(fp, "%s %s", name, phone) != EOF) 
    {
        printf("Name: %s  Phone: %s\n", name, phone);
    }
    fclose(fp);
}
void searchContact() 
{
    char name[30], phone[15], searchName[30];
    int found = 0;
    fp = fopen("phonebook.txt", "r");
    if (fp == NULL) 
    {
        printf("No contacts found.\n");
        return;
    }
    printf("\nEnter name to search: ");
    scanf("%s", searchName);
    while (fscanf(fp, "%s %s", name, phone) != EOF) 
    {
        if (strcmp(name, searchName) == 0) 
        {
            printf("Contact Found!\n");
            printf("Name: %s  Phone: %s\n", name, phone);
            found = 1;
            break;
        }
    }
    if (found==0)
    {
        printf("Contact not found.\n");
    }
    fclose(fp);
}
int main() 
{
    int choice;
    do 
    {
        printf("\n--- PHONE BOOK MENU ---\n");
        printf("1. Add Contact\n");
        printf("2. Display All Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Update Contact\n");
        printf("5. Delete Contact\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) 
        {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: updateContact(); break;
            case 5: deleteContact(); break;
            case 6: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);
    return 0;
}