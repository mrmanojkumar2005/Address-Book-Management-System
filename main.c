/*
NAME : MANOJ KUMAR K
STUDENT ID : 26012_023
CLASS: 26025B
STARTING DATE:30-11-2026
ENDING DATE:15-12-2026

DESCRIPTION : The following functions are implemented in the Address Book project to manage contacts:

createContact()       : Collects a name, mobile number, and email from the user.
                      : Validates the entered details and checks for duplicate phone numbers or email addresses.
                      : Stores the valid contact in memory and saves the updated list to a file.

searchContact()       : Allows the user to search by name, mobile number, or email address.
                      : Displays all matching contacts with their index numbers.
                      : Returns to the menu when the user selects the back option or when a match is found.

editContact()         : Searches for a contact and displays all matching records.
                      : Lets the user select one contact by its displayed index.
                      : Allows editing of the name, phone number, or email and saves the updated details.

deleteContact()       : Searches for a contact and displays all matching records.
                      : Lets the user select one contact by its displayed index.
                      : Removes the selected contact, shifts the remaining contacts, and updates the saved file.

listContacts()        : Sorts and displays all saved contacts in a formatted table.
                      : The user can choose sorting by name, phone number, or email address.
                      : Uses bubble sort to arrange the contacts in ascending order.

saveContactsToFile()  : Writes all current contacts to "contacts.txt" in comma-separated format.
                      : Ensures that contact data remains available after the application is closed.

initialize()          : Sets the contact count to zero before starting the application.
                      : Loads previously saved contacts from "contacts.txt" into memory.

saveAndExit()         : Saves the latest contact list before closing the application.
                      : Terminates the program after the save operation is completed.
*/
#include <stdio.h>
#include "contact.h"

int main()
 {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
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
