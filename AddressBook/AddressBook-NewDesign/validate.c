#include "contact.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

int i = 0;//intializing the loop variable

// Function to validate name (only alphabets and spaces allowed)
int validate_name(char *str)//function prototype for validating name
{
    while (str[i] != '\0')//checking the till end of string
    {
        //it checks the name validates it contains only the characters and spaces
        if ((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z') || (str[i] == ' '))
        {
            return 1; // valid name found
            i++;//incrementing the index value
        }
        return 0; // invalid name
    }
}

// Function to validate phone number and check for duplicates
int validate_phone(char *str, AddressBook *addressBook)//function prototype for validating a number
{
    if ((strlen(str) != 10)) // phone number must be 10 digits of count
    {
        printf("phone number should contain only 10 digits\n");//otherwise prints the message
        return 0;//exit the code
    }

    // check if number already exists
    for (int j = 0; j < addressBook->contactCount; j++)//checking for duplicate contact is present or not
    {
        if ((strcmp(addressBook->contacts[j].phone, str) == 0))//compares contacts if found
        {
            printf("Entered number already exists\n");//prints the message
            return 0;//otherwise exit the code
        }
    }

    // check each character is a digit
    for(int i=0; str[i] !='\0';i++)
    {
        if(!isdigit(str[i]))
        {
            printf("Invalid phone number!(contains non-digit characters)\n");
            return 0;
        }
    }
    return 1; // invalid phone number
}

// Function to validate email address
int validate_email(char *str, AddressBook *addressBook)//function prototype for validating the mail
{
    // check if email already exists
    for (int j = 0; j < addressBook->contactCount; j++)//checkinf if duplicate mail is there or not
    {
        if ((strcasecmp(addressBook->contacts[j].email, str) == 0))//compares the mails,if matches
        {
            printf("Email address already exists!!");//then it prints message
            return 0;//otherwise exit the code
        }
    }

    // find '@' and '.' should present inthe string
    char *p1 = strchr(str, '@');//to check '@' is present
    char *p2 = strstr(str, ".");//to check '.' is present

    if (!p1 || !p2) // string must contain '@' and '.'or not
    {
        printf("Email must contain '@' and '.'");//if not prints the message
        return 0;//exit the code
    }

    if (p2 < p1) // checking '@' must come before '.' or not
    {
        printf("@ must come before . ");//if not prints the message
        return 0;//exit the program
    }

    if (p1 == str) // checking text is must have username before '@' or not
    {
        printf("Missing text before '@' ");//if not prints the message
        return 0;//exit the code
    }

    if (*(p2 + 1) == ' ') // checking domain cannot end with '.' or not
    {
        printf("Email domain cannot end with '.' ");//if not prints the message
        return 0;//exits the code
    }

    if (p2 == p1 + 1) // checking must have text between '@' and '.' or not
    {
        printf("There must be text between @ and . ");//if not prints the message
        return 0;//exits the code
    }

    // email must start with lowercase letter
    if (!(str[i] >= 'a' && str[i] <= 'z'))
    {
        printf("Email must start with a lowercase letter.");//if not prints the message
        return 0;//exit the code
    }

    // username part must contain only lowercase or digits
    for (int i = 0; i < (p1 - str); i++)
    {
        if (!((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= '0' && str[i] <= '9')))//checking is having only lowercase and digits
        {
            printf("Email username must be lowercase or digits only");//if not prints the message
            return 0;//exit the code 
        }
    }

    return 1; // valid email 
}
