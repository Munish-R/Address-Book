#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

// ---------- LIST ----------
void listContacts(AddressBook *ab) // display all contacts
{
    if (ab->contactCount == 0) // if no contacts exist
    {
        printf("----------------------\n");
        printf("| No contacts found! |\n");
        printf("----------------------\n");
        return;
    }

    printf("\n============================= CONTACT LIST =============================\n");
    printf("------------------------------------------------------------------------\n");
    printf("%-6s %-20s %-20s %-30s\n","Slno","Name","Phone Number","Email ID");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < ab->contactCount; i++) // loop through contacts
    {
        printf("%-6d %-20s %-20s %-30s\n",
               i + 1,
               ab->contact[i].name,
               ab->contact[i].phone,
               ab->contact[i].email);
    }
     printf("------------------------------------------------------------------------\n");
}

// ---------- INIT ----------
void initialize(AddressBook *ab) // initialize structure
{
    ab->contactCount = 0;  // set count to 0
}

// ---------- SAVE ----------
void saveAndExit(AddressBook *ab) // save contacts and exit

{
    saveContactsToFile(ab);  // save to file

    printf("----------------------------------\n");
    printf("| Saved successfully. Exiting... |\n");
    printf("----------------------------------\n");

    exit(0);
}

// ---------- NAME ----------
int isValidName(const char *name)
{
    int len = strlen(name); // get length

    if (len < 4) // minimum 4 chars

    {
        printf("-------------------------------------------\n");
        printf("| Name must contain at least 4 characters |\n");
        printf("-------------------------------------------\n");
        return 0;
    }

    for (int i = 0; i < len; i++) // loop chars
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z') ||
              name[i] == ' '))
        {
            printf("--------------------------------------\n");
            printf("| Name should contain only alphabets |\n");
            printf("--------------------------------------\n");
            return 0;
        }
    }
    return 1;
}

// ---------- PHONE ----------
int isValidPhone(const char *phone)
{
    if (strlen(phone) != 10) // must be 10 digits
    return 0;
    if (phone[0] < '6' || phone[0] > '9') // first digit rule 
    return 0;

    for (int i = 0; phone[i]; i++) // check digits
        if (phone[i] < '0' || phone[i] > '9')
            return 0;

    return 1;
}

int isDuplicatePhone(AddressBook *ab, const char *phone)
{
    for (int i = 0; i < ab->contactCount; i++)
        if (strcmp(ab->contact[i].phone, phone) == 0)
            return 1;
    return 0;
}

// ---------- EMAIL ----------
int isValidEmail(const char *email)
{
    int atCount = 0;
    int len = strlen(email);

    if (!(email[0] >= 'a' && email[0] <= 'z')) // start lowercase
    return 0;

    for (int i = 0; email[i]; i++)
    {
        if (email[i] >= 'A' && email[i] <= 'Z') // no uppercase
        return 0;

        if (email[i] == '@') atCount++;

        if (email[i] == '.' && email[i+1] == '.') // no ".."
        return 0;

        if (!((email[i] >= 'a' && email[i] <= 'z') ||
              (email[i] >= '0' && email[i] <= '9') ||
              email[i] == '@' || email[i] == '.'))
            return 0;
    }

    if (atCount != 1) return 0; // only one '@'

    if (strcmp(email + len - 4, ".com") != 0) // must end .com
    return 0;

    char *atPtr = strchr(email, '@');
    char *dotPtr = strstr(email, ".com");

    if (!atPtr || !dotPtr) 
    return 0;

    if (dotPtr == atPtr + 1) // prevent @.com
    return 0;

    return 1;
}

int isDuplicateEmail(AddressBook *ab, const char *email)
{
    for (int i = 0; i < ab->contactCount; i++)
        if (strcmp(ab->contact[i].email, email) == 0)
            return 1;
    return 0;
}

// ---------- CREATE ----------
void createContact(AddressBook *ab)
{
    char name[50], phone[15], email[100];
    int attempts;

    attempts = 3;
    while (attempts--)
    {
        printf("Enter Name: ");
        scanf(" %49[^\n]", name);

        if (isValidName(name)) break;

        printf("-----------------------------------\n");
        printf("| Invalid Name! Attempts left: %d |\n", attempts);
        printf("-----------------------------------\n");
    }
    if (attempts < 0) return;

    attempts = 3;
    while (attempts--)
    {
        printf("Enter Phone: ");
        scanf("%14s", phone);

        if (isValidPhone(phone) && !isDuplicatePhone(ab, phone)) break;

        printf("----------------------------------------------\n");
        printf("| Invalid/Duplicate Phone! Attempts left: %d |\n", attempts);
        printf("----------------------------------------------\n");
    }
    if (attempts < 0) return;

    attempts = 3;
    while (attempts--)
    {
        printf("Enter Email: ");
        scanf("%99s", email);

        if (isValidEmail(email) && !isDuplicateEmail(ab, email)) break;

        printf("----------------------------------------------\n");
        printf("| Invalid/Duplicate Email! Attempts left: %d |\n", attempts);
        printf("----------------------------------------------\n");
    }
    if (attempts < 0) return;

    strcpy(ab->contact[ab->contactCount].name, name);
    strcpy(ab->contact[ab->contactCount].phone, phone);
    strcpy(ab->contact[ab->contactCount].email, email);

    ab->contactCount++;

    printf("---------------------------------\n");
    printf("| Contact created successfully! |\n");
    printf("---------------------------------\n");
}

// ---------- SEARCH ----------
void searchContact(AddressBook *ab)
{
    char key[100];
    int found = 0;

    printf("Enter name/phone/email: ");
    scanf(" %99[^\n]", key);

    for (int i = 0; i < ab->contactCount; i++)
    {
        if (strcmp(ab->contact[i].name,key)==0 ||
            strcmp(ab->contact[i].phone,key)==0 ||
            strcmp(ab->contact[i].email,key)==0)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("----------------------\n");
        printf("| Contact not found! |\n");
        printf("----------------------\n");
        return;
    }

    printf("\n============================= CONTACT FOUND ============================\n");
    printf("------------------------------------------------------------------------\n");
    printf("%-6s %-20s %-20s %-30s\n","Slno","Name","Phone Number","Email ID");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < ab->contactCount; i++)
    {
        if (strcmp(ab->contact[i].name,key)==0 ||
            strcmp(ab->contact[i].phone,key)==0 ||
            strcmp(ab->contact[i].email,key)==0)
        {
            printf("%-6d %-20s %-20s %-30s\n",
                   i+1,
                   ab->contact[i].name,
                   ab->contact[i].phone,
                   ab->contact[i].email);
        }
    }

    printf("------------------------------------------------------------------------\n");
}

// ---------- EDIT ----------
void editContact(AddressBook *ab)
{
    int choice;
    char key[100];
    int foundIndex[100], count = 0;

    printf("Edit by:\n1.Name\n2.Phone\n3.Email\nChoose one option: ");
    scanf("%d",&choice);

    if (choice == 1)
        printf("Enter name: ");
    else if (choice == 2)
        printf("Enter phone number: ");
    else if (choice == 3)
        printf("Enter email: ");
    else
        return;

    scanf(" %99[^\n]", key);

    for (int i=0;i<ab->contactCount;i++)
    {
        if ((choice==1 && strcmp(ab->contact[i].name,key)==0) ||
            (choice==2 && strcmp(ab->contact[i].phone,key)==0) ||
            (choice==3 && strcmp(ab->contact[i].email,key)==0))
        {
            foundIndex[count++] = i;
        }
    }

    if (count == 0)
    {
        printf("----------------------\n");
        printf("| Contact not found! |\n");
        printf("----------------------\n");
        return;
    }

    printf("\n============================ CONTACT FOUND ============================\n");
    printf("------------------------------------------------------------------------\n");
    printf("%-6s %-20s %-20s %-30s\n","Slno","Name","Phone Number","Email ID");
    printf("------------------------------------------------------------------------\n");

    for (int i=0;i<count;i++)
    {
        int idx = foundIndex[i];
        printf("%-6d %-20s %-20s %-30s\n",
               i+1,
               ab->contact[idx].name,
               ab->contact[idx].phone,
               ab->contact[idx].email);
    }

    printf("------------------------------------------------------------------------\n");

    int select;
    printf("Enter SLNO to edit: ");
    scanf("%d",&select);

    if (select < 1 || select > count)
    {
        printf("----------------------\n");
        printf("| Invalid selection! |\n");
        printf("----------------------\n");
        return;
    }

    int index = foundIndex[select - 1];

    int field;
    printf("1.Edit Name\n2.Edit Phone\n3.Edit Email\nChoose one option: ");
    scanf("%d",&field);

    char temp[100];

    if (field==1)
    {
        printf("Enter new name: ");
        scanf(" %49[^\n]", temp);
        if (isValidName(temp))
            strcpy(ab->contact[index].name,temp);
    }
    else if (field==2)
    {
        printf("Enter new phone: ");
        scanf("%14s", temp);
        if (isValidPhone(temp))
            strcpy(ab->contact[index].phone,temp);
    }
    else if (field==3)
    {
        printf("Enter new email: ");
        scanf("%99s", temp);
        if (isValidEmail(temp))
            strcpy(ab->contact[index].email,temp);
    }

    printf("-------------------------\n");
    printf("| Updated successfully! |\n");
    printf("-------------------------\n");
}

// ---------- DELETE ----------
void deleteContact(AddressBook *ab)
{
    char key[100];
    int foundIndex[100], count = 0;

    printf("Enter name/phone/email to delete: ");
    scanf(" %99[^\n]", key);

    for (int i=0;i<ab->contactCount;i++)
    {
        if (strcmp(ab->contact[i].name,key)==0 ||
            strcmp(ab->contact[i].phone,key)==0 ||
            strcmp(ab->contact[i].email,key)==0)
        {
            foundIndex[count++] = i;
        }
    }

    if (count == 0)
    {
        printf("| Contact not found! |\n");
        return;
    }

    printf("\n============================ CONTACT FOUND =============================\n");
    printf("------------------------------------------------------------------------\n");
    printf("%-6s %-20s %-20s %-30s\n","Slno","Name","Phone Number","Email ID");
    printf("------------------------------------------------------------------------\n");

    for (int i=0;i<count;i++)
    {
        int idx = foundIndex[i];
        printf("%-6d %-20s %-20s %-30s\n",
               i+1,
               ab->contact[idx].name,
               ab->contact[idx].phone,
               ab->contact[idx].email);
    }

    printf("------------------------------------------------------------------------\n");

    int select;
    printf("Enter SLNO to delete: ");
    scanf("%d",&select);

    if (select < 1 || select > count)
    {
        printf("----------------------\n");
        printf("| Invalid selection! |\n");
        printf("----------------------\n");
        return;
    }

    int index = foundIndex[select - 1];

    for (int i=index;i<ab->contactCount-1;i++)
        ab->contact[i]=ab->contact[i+1];

    ab->contactCount--;

    printf("-------------------------\n");
    printf("| Deleted successfully! |\n");
    printf("-------------------------\n");
}