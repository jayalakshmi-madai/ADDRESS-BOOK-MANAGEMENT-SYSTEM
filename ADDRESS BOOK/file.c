#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("Contacts.csv", "w+"); // open/create file in w+ mode

    if (fp == NULL)
    {
        printf("Error: Could not open file for saving.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        // print the contacts to the file
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("Contacts.csv", "r"); // open file in read mode

  
  
    if (fp == NULL)
    {
        printf("No existing contacts file found. Starting fresh.\n");
        return;
    }

    // read from file using fscanf and store in memory
    while (addressBook->contactCount < MAX_CONTACTS &&
           fscanf(fp, "%49[^,],%19[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
    }

    fclose(fp);

    printf("Contacts loaded successfully.\n");
}