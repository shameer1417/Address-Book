#include <stdio.h>
#include "file.h"

// Function to save all contacts to a file
void saveContactsToFile(AddressBook *addressBook) 
{
    int i = 0;//loop variable through the contacts
    FILE *contacts = fopen("contacts.csv", "w"); // Open file for writing using fopen

    if (contacts == NULL)//if file contains no contacts
    {
        printf("File opening error for writing\n");//print the message
        return; // Exit function if file couldn't be opened
    }

    fprintf(contacts, "%d\n", addressBook->contactCount); // Write the number of contacts count

    for (i = 0; i < addressBook->contactCount; i++)//running the loop till the contact count times
    {
        // Write each contact's details to file
        fprintf(contacts, "%s,%s,%s\n",addressBook->contacts[i].name, //writes the name
                                       addressBook->contacts[i].phone, //writes the phone
                                       addressBook->contacts[i].email); //writes the email
    }

    fclose(contacts); // Close the file using fclose
    printf("Contacts saved successfully.\n");//prints the message successfully
}

// Function to load all contacts from a file
void loadContactsFromFile(AddressBook *addressBook) //function prototype to load contacts to file
{
    int i = 0;//loop variable run through the contacts
    printf("Trying to open file...\n");//it shows already opened

    FILE *contacts = fopen("contacts.csv", "r"); // Open file for reading

    if (contacts == NULL)//if no contacts in the file 
    {
        printf("File opening error for reading\n");//prints the message
        return; // Exit function if file couldn't be opened
    }

    fscanf(contacts, "%d\n", &(addressBook->contactCount)); // Read the number of contacts to file

    for (i = 0; i < addressBook->contactCount; i++)//running the loop till the contactcount times
    {
        // Read each contact's details
        fscanf(contacts, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name, //reads the name
                                                addressBook->contacts[i].phone,  //reads phone number
                                                addressBook->contacts[i].email);  //reads the email
    }

    printf("Contact count: %d\n", addressBook->contactCount);//prints count value at firstline of the file
    fclose(contacts); // Close the file using fclose
}
