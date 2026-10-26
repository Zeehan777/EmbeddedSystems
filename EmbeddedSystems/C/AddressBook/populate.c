#include <stdio.h>
#include <string.h>
#include "populate.h"

void populateAddressBook(AddressBook *addressBook)
{
    FILE *file = fopen("contacts.txt", "r");

    if (file == NULL) {
        printf("No existing contacts file found.\n");
        return;
    }

    char line[150];
    addressBook->contactCount = 0;

    while (fgets(line, sizeof(line), file) != NULL &&
           addressBook->contactCount < MAX_CONTACTS)
    {
        Contact *c = &addressBook->contacts[addressBook->contactCount];

        sscanf(line, "%49[^,],%19[^,],%49[^\n]",
               c->name, c->phone, c->email);

        addressBook->contactCount++;
    }

    fclose(file);
}
