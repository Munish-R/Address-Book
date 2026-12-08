#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "w");

    if (!fp)
    {
        printf("Error saving file!\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contact[i].name,
                addressBook->contact[i].phone,
                addressBook->contact[i].email);
    }

    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "r");

    if (!fp)
        return;

    while (fscanf(fp, "%49[^,],%14[^,],%99[^\n]\n",
                  addressBook->contact[addressBook->contactCount].name,
                  addressBook->contact[addressBook->contactCount].phone,
                  addressBook->contact[addressBook->contactCount].email) != EOF)
    {
        addressBook->contactCount++;
    }

    fclose(fp);
}