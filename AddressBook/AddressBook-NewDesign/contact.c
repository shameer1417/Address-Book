#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortChoice)// Define a function named listContacts that takes two parameters —
{
    for (int i = 0; i < addressBook->contactCount - 1; i++)//Start the outer loop for bubble sort.
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)//Inner loop of bubble sort.
        {
            int cmp = 0; //Initialize a comparison result variable to 0.
            if (sortChoice == 1) //If user selected option 1, compare contact names alphabetically.
                cmp = strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
            else if (sortChoice == 2) //If user selected option 2, compare phone numbers as strings.
                cmp = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
            else if (sortChoice == 3) //If user selected option 3, compare email addresses alphabetically.
                cmp = strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
            if (cmp > 0) //If cmp is positive, meaning element j is greater than j+1,
            {
                Contact temp = addressBook->contacts[j];//swap both contacts an store using contact temp variable
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
    printf("s.no\tName\tphone_no\tEmail\n");//Print the table header for contact list.
    printf("--------------------------------------------------\n");//Print a separating line for neat table formatting.
    for(int i=0;i<(addressBook->contactCount);i++) //Start a loop to display all contacts from index 0 to contactCount - 1.
    {
        printf("%d\t%s\t%s\t%s\t\n",(i+1),addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)//Define a function named createContact that accepts a pointer to an AddressBook
{
    char names[10];
    char phone[10];
    char email_id[50];
	printf("Enter the name : ");//Prompt the user to enter the contact name.
    getchar();//Consume one character from stdin
    scanf("%[^\n]",names);//Read characters into names up to (but not including) the newline. Input will stop when user presses Enter.
    if(validate_name(names))//If validation returns true
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name,names);//store the name using strcpy
    }
    else //If validation fails
    {
        printf("The name is invalid,please try again");//print the message
        return;
    }
   // strcpy(addressBook->contacts[addressBook->contactCount].name,names);
    printf("enter the phone number : "); //Prompt the user to enter the phone number.
    scanf("%s",phone); //Read a whitespace-delimited token into phone. Stops at whitespace.
    if(validate_phone(phone,addressBook)) //Call validate_phone(phone, addressBook) to check format/uniqueness.
    {
        strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);//stores phone number using strcpy
    }
    else //If invalid
    {
        printf("The phone_no is invalid,please try again");//prints the message
        return;
    }
    //strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    printf("Enter the email_id : ");//Prompt user for email address.
    scanf("%s",email_id);//Read a whitespace-delimited token into email_id
    strcpy(addressBook->contacts[addressBook->contactCount].email,email_id);//Copy the email string into the new contact's email field. No validation here — it assumes email is okay.
    (addressBook->contactCount)++;//Increment contactCount to record that one more contact exists in the address book.
    printf("contact created succesfully updated");//Print a success message.
    saveContactsToFile(addressBook);//Persist the updated address book to file by calling saveContactsToFile
    
}

int searchContact(AddressBook *addressBook) //Define a function searchContact that accepts a pointer to an AddressBook and returns an int (1 if found, 0 if not).
{
    char name[20]; //name up to 19 chars + NUL,
    char phone_no[10]; //phone_no up to 9 chars + NUL,
    char email_id[20]; //email_id up to 19 chars + NUL
    printf("Enter the choice to search the contact\npress 1 for Name seach;\npress 2 for phone_no search;\npress 3 for email_id search;\n");//Print the search-menu prompt telling the user how to choose search type.
        int searchchoice,found=0; //Declare searchchoice to store user menu selection and found initialized to 0
        printf("Enter your choice : \n");
        scanf("%d",&searchchoice);//Prompt for and read the integer searchchoice.
        switch(searchchoice)
        {
            case 1:  //Start a switch on the user choice. Case 1 = search by name.
                printf("Enter the name to search contact: ");//Prompt the user for the name to search.
                getchar();//Call getchar() to (attempt to) consume a leftover newline.
                scanf("%[^\n]",name);//Use scanf("%[^\n]", name) to read the whole line up to newline into name.
                for(int i=0;i<addressBook->contactCount;i++)//Loop over every contact from 0 to contactCount - 1.
                {
                    if(strcasecmp(addressBook->contacts[i].name,name)==0)//Compare contacts[i].name to the searched name with strcasecmp() (case-insensitive).
                    {
                        printf("index value is: %d\n",i);
                        printf("Name: %s\n",addressBook->contacts[i].name);
                        printf("phone: %s\n",addressBook->contacts[i].phone);
                        printf("email: %s\n",addressBook->contacts[i].email);
                        found=1;//If equal: print the index and the contact details, set found = 1.
                    
                    }
                }
                break;//break exits the switch after case 1.
            case 2:
                 printf("enter the phone to search phonenumber: ");//search by phone. Prompt for phone, then read a whitespace-delimited token into phone_no.
                 scanf("%s",phone_no);
                 for(int i=0;i<addressBook->contactCount;i++)//Loop over all contacts.
                {
                    if(strcasecmp(addressBook->contacts[i].phone,phone_no)==0)//Compare stored phone with entered phone_no using strcasecmp() (case-insensitive).
                    {
                        printf("index value is: %d\n",i);
                        printf("Name: %s\n",addressBook->contacts[i].name);
                        printf("phone: %s\n",addressBook->contacts[i].phone);
                        printf("email: %s\n",addressBook->contacts[i].email);
                        found=1;//If match: print index and full contact, set found = 1
                        
                    }
                }
                 break;//After loop, break out of switch.
            case 3:
                  printf("enter the email_id to search: ");//search by email. Prompt and read token into email_id.
                  scanf("%s",email_id);//scanf("%s",...) without width can overflow.
                  for(int i=0;i<addressBook->contactCount;i++)//Loop through contacts.
                {
                    if(strcasecmp(addressBook->contacts[i].email,email_id)==0)//Compare stored email with entered email_id case-insensitively.
                    {
                        printf("index value is: %d\n",i);//Print contact and set found=1 on matches.
                        printf("index value is: %d\n",i);
                        printf("Name: %s\n",addressBook->contacts[i].name);
                        printf("phone: %s\n",addressBook->contacts[i].phone);
                        printf("email: %s\n",addressBook->contacts[i].email);
                        found=1;
                    
                    }
                }
                  break;//break exits switch. End of switch
        }
        if(!found)//If found is still 0 (no matches printed), print "contact not found" and return 0.
        {
            printf("contact not found\n");//prints the message 
            return 0;//exit the function
        }
        return 1;//Otherwise return 1 to indicate at least one match was found.
}

void editContact(AddressBook *addressBook)//Define a function editContact that takes a pointer to AddressBook
{
    int res=searchContact(addressBook);//Call searchContact(addressBook) and store the result in res. This prints matches and returns 1 if at least one match was found, otherwise 0.
    if(res==0)//If searchContact returned 0, inform the user that no matching contact was found and editing cannot proceed.
    {
        printf("contact not available in the list can't edit the contact");//prints the message
    }
    if(res==1)//If searchContact returned 1, declare local buffers to hold new values and variables for the edit menu choice and contact index.
    {
        char edited_name[20];
        char edited_phone_no[10];
        char edited_email[20];
        int edit_choice;
        int index;
        printf("Enter the choice to edit the contact details\npress 1 to edit the Name:\npress 2 to edit the phone number:\npress 3 to edit the email_id:");
        scanf("%d",&edit_choice);//reading the editing choice from user
        printf("Enter contact list number: ");
        scanf("%d",&index);//Print the editing menu and read the user’s numeric edit_choice.
        switch(edit_choice)
        {
            case 1:
                   printf("Enter the new_name: ");//Prompt for the new name
                   getchar();//Call getchar() to consume leftover newline.
                   scanf("%[^\n]",edited_name);//Use scanf("%[^\n]", edited_name) to read the whole line into edited_name.
                   
                  validate_name(edited_name);//Call validate_name(edited_name) — but do not check its return value.
                   strcpy(addressBook->contacts[index].name,edited_name);//Copy edited_name into the contact’s name field via strcpy.
                   printf("New name is edited succesfully\n");//Print success message and break the switch.
                   break;
            case 2:
                   printf("Enter the new_phone_no: ");
                   scanf("%s",edited_phone_no);//prompt and read the new phone into edited_phone_no with %s.
                  validate_phone(edited_phone_no,addressBook); //           
                   strcpy(addressBook->contacts[index].phone,edited_phone_no);//Call validate_phone(edited_phone_no, addressBook) — again without checking the return.
                   printf("New phone number is edited succesfully\n");//Copy the phone into the contact and print success
                   break;
            case 3:
                   printf("Enter the new_email_id: ");//Prompt and read new email into edited_email.
                   scanf("%s",edited_email);
                   validate_email(edited_email,addressBook);//Call validate_email(edited_email, addressBook) — no return check.
                   strcpy(addressBook->contacts[index].email,edited_email);//Copy email to contact and print success.
                   printf("New email_id is edited succesfully!\n");//prints the message
                   break;
            default: //Default branch prints invalid choice. End of switch, end of if (res==1), end of function.
                   printf("Invalid choice please try again!");//prints the message
                   break;
                 
        }
    }


}
void deleteContact(AddressBook *addressBook)//Define deleteContact and call searchContact to let the user find the contact to delete
{
   
   int res=searchContact(addressBook);//res indicates whether duplicate were found.
    if(res==0) //If no matches found, inform the user.
    {
        printf("contact not available to delete");//if not print the message
    }
    if(res==1) //If matches found: declare index, prompt for index to delete, and read it.
    {
         int index;
         printf("Enter index number to delete the contact: ");
         scanf("%d",&index);//read the index value from the user
        for(int i=index;i<addressBook->contactCount;i++) //Shift every contact after index left by one slot: assign contacts[i+1] into contacts[i] for i = index..contactCount-1.
        {
            addressBook->contacts[i]=addressBook->contacts[i+1];//moving the index value to before index after deleting
        }
        (addressBook->contactCount)--;//Decrease contactCount by 1 to reflect deletion.

    }
   
}