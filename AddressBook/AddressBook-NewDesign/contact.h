#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100 // maximum number of contacts allowed

// Structure to store individual contact details
typedef struct {
    char name[50];   // contact's name
    char phone[20];  // contact's phone number
    char email[50];  // contact's email address
} Contact;

// Structure to store the address book
typedef struct {
    Contact contacts[100]; // array of contacts
    int contactCount;      // current number of contacts
} AddressBook;

// Function declarations for contact management
void createContact(AddressBook *addressBook);            // add a new contact
int searchContact(AddressBook *addressBook);             // search for a contact
void editContact(AddressBook *addressBook);              // edit an existing contact
void deleteContact(AddressBook *addressBook);            // delete a contact
void listContacts(AddressBook *addressBook, int sortCriteria); // list contacts with sorting
void initialize(AddressBook *addressBook);              // initialize the address book
void saveContactsToFile(AddressBook *addressBook);      // save contacts to a file

// Validation functions
int validate_name(char *str);                            // validate name input
int validate_phone(char *str, AddressBook *addressBook); // validate phone input
int validate_email(char *str, AddressBook *addressBook); // validate email input

#endif // CONTACT_H
