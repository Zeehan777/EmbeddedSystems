#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "contact.h"
#include "populate.h"

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
}

void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address Book is full!\n");
        return;
    }

    Contact *c = &addressBook->contacts[addressBook->contactCount];

    printf("Enter Name: ");
    scanf(" %[^\n]", c->name);

    printf("Enter Phone: ");
    scanf("%s", c->phone);

    printf("Enter Email: ");
    scanf("%s", c->email);

    addressBook->contactCount++;
    printf("Contact added successfully!\n");
}

void listContacts(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0) {
        printf("No contacts available.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("\nContact %d\n", i + 1);
        printf("Name : %s\n", addressBook->contacts[i].name);
        printf("Phone: %s\n", addressBook->contacts[i].phone);
        printf("Email: %s\n", addressBook->contacts[i].email);
    }
}

void searchContact(AddressBook *addressBook)
{
    char searchName[50];

    printf("Enter name to search: ");
    scanf(" %[^\n]", searchName);

    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, searchName) == 0) {
            printf("\nContact Found!\n");
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
            return;
        }
    }

    printf("Contact not found.\n");
}

void editContact(AddressBook *addressBook)
{
    char searchName[50];

    printf("Enter name to edit: ");
    scanf(" %[^\n]", searchName);

    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, searchName) == 0) {

            printf("Enter new phone: ");
            scanf("%s", addressBook->contacts[i].phone);

            printf("Enter new email: ");
            scanf("%s", addressBook->contacts[i].email);

            printf("Contact updated successfully!\n");
            return;
        }
    }

    printf("Contact not found.\n");
}

void deleteContact(AddressBook *addressBook)
{
    char searchName[50];

    printf("Enter name to delete: ");
    scanf(" %[^\n]", searchName);

    for (int i = 0; i < addressBook->contactCount; i++) {

        if (strcmp(addressBook->contacts[i].name, searchName) == 0) {

            for (int j = i; j < addressBook->contactCount - 1; j++) {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }

            addressBook->contactCount--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }

    printf("Contact not found.\n");
}

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *file = fopen("contacts.txt", "w");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(file, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(file);
    printf("Contacts saved successfully!\n");
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    printf("Exiting program...\n");
    exit(0);
}
