#include <stdio.h>
#include "contact.h"

int main() {
    int choice, sortChoice; 
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book with zero contacts

    do {
        // Display menu options
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n"); 
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");        
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice); // Read user choice

        switch (choice) {
            case 1:
                createContact(&addressBook); // Add a new contact
                break;
            case 2:
                searchContact(&addressBook); // Search for an existing contact
                break;
            case 3:
                editContact(&addressBook); // Edit a contact's details
                break;
            case 4:
                deleteContact(&addressBook); // Delete a contact
                break;
            case 5:
                printf("Enter sort choice for listing (1: Name, 2: Phone, 3: Email): ");
                scanf("%d", &sortChoice);        
                listContacts(&addressBook, sortChoice); // List all contacts with sorting
                break;
            case 6:
                printf("Saving contacts...\n");
                saveContactsToFile(&addressBook); // Save all contacts to file
                break;  
            default:
                printf("Invalid choice. Please try again.\n"); // Handle invalid input
        }
    } while (choice != 7); // Repeat until user chooses to exit

    return 0; // Exit program
}
