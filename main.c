/*Name = Munish R
Date = 28/04/2026
Batch ID = 26001_019
Project Description = This project is a Contact Management System written in C 
that allows users to store and manage contact details efficiently. 
Each contact contains a name, phone number, and email ID, which are 
stored using structures and arrays.

The program provides the following functionalities:

Create Contact → Adds a new contact with validation (phone and email)
Search Contact → Finds a contact using name, phone, or email
Edit Contact → Updates name, phone, or email using serial number
Delete Contact → Removes a contact using serial number
List Contacts → Displays all contacts in a tabular format
Save and Exit → Stores contacts permanently in a file

The program uses:

Structures (struct) → to store contact details
Arrays → to manage multiple contacts
Functions → to perform operations like create, search, edit, delete
File operations → to save and load contacts*/
#include <stdio.h>
#include "contact.h"
#include "file.h"

int main() 
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    loadContactsFromFile(&addressBook);
    
    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        // printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
