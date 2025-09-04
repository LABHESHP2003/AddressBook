#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

int strcmpfunc(char *s1, char *s2);
int findContactIndex(AddressBook *addressBook, int choice, char *searchTerm);

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    printf("\n");
    printf("Sort the contacts based on : (1)Name (2)Mobile No. (3)Mail_ID \n");

    switch (sortCriteria)
    {
    case 1:
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            int swapped = 0;
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmpfunc(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                    swapped = 1;
                }
            }
            if (!swapped)
            {
                break;
            }
        }
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("%s %s %s \n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        break;

    case 2:
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            int swapped = 0;
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmpfunc(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                    swapped = 1;
                }
            }
            if (!swapped)
            {
                break;
            }
        }
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("%s %s %s \n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        break;

    case 3:
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            int swapped = 0;
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmpfunc(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                    swapped = 1;
                }
            }
            if (!swapped)
            {
                break;
            }
        }
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("%s %s %s \n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        break;
    default:
        printf("Invalid sort criteria.\n");
        break;
    }
}
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

int name_validator(char *name)
{
    if (*name == '\0')
    {
        return 0;
    }

    for (int i = 0; name[i] != '\0'; i++)
    {
        char ch = name[i];

        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch == ' ')))
        {
            return 0;
        }
    }
    return 1;
}

int mobile_validator(char *mob_no)
{
    if (*mob_no == '\0')
    {
        return 0;
    }

    for (int i = 0; mob_no[i] != '\0'; i++)
    {
        int digit = mob_no[i];

        if (!(digit >= '0' && digit <= '9'))
        {
            return 0;
        }
    }
    return 1;
}

int mail_validator(char *mail)
{
    if (*mail == '\0')
    {
        return 0;
    }
    int found = 0;

    for (int i = 0; mail[i] != '\0'; i++)
    {
        char ch = mail[i];

        if (ch == '@')
        {
            found = 1;
        }
        if (ch == '.' && found == 0)
        {
            return 0;
        }
    }
    return found;
}

void GetValidName(char *user_name)
{
    int valid;
    do
    {
        // Get Name
        printf("Enter the name : ");
        scanf(" %[^\n]", user_name);

        // Validate Name;

        valid = name_validator(user_name);

        if (!valid)
        {
            printf("Entered Name is INVALID!\n");
        }
    } while (!valid);
}

void GetValidMobile(char *mobile)
{
    int valid_mob;
    do
    {
        // Get User Mobile No;
        printf("Enter the Mobile No. : ");
        scanf(" %10[^\n]", mobile);

        // Validate Mobile No;
        valid_mob = mobile_validator(mobile);

        if (!valid_mob)
        {
            printf("Entered Mobile No. is INVALID!\n");
        }
    } while (!valid_mob);
}

void GetValidMail(char *mail)
{
    int valid_mail;
    do
    {
        // Get User Mail;
        printf("Enter the Email ID: ");
        scanf(" %49[^\n]", mail);

        // Validate Mail;
        valid_mail = mail_validator(mail);

        if (!valid_mail)
        {
            printf("Entered Email is INVALID!\n");
        }
    } while (!valid_mail);
}

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    char user_name[50], mobile[10], mail[50];

    GetValidName(user_name);
    GetValidMobile(mobile);
    GetValidMail(mail);

    // Save contact in the structure
    strcpy(addressBook->contacts[addressBook->contactCount].name, user_name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, mobile);
    strcpy(addressBook->contacts[addressBook->contactCount].email, mail);

    addressBook->contactCount++;
    saveContactsToFile(addressBook);
    printf("INFO: Contact added successfully...:)\n");
}

int strcmpfunc(char *s1, char *s2)
{
    while (*s1 && *s2 && *s1 == *s2)
    {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

void searchContact(AddressBook *addressBook)
{
    // Define the logic for search
    char search_term[50];

    printf("Search By : (1)Name (2)Mobile No. (3)Mail_ID \n:");
    int choice;
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
    {
        GetValidName(search_term);
        break;
    }

    case 2:
    {
        GetValidMobile(search_term);
        break;
    }

    case 3:
    {
        GetValidMail(search_term);
        break;
    }
    default:
        printf("Invalid choice.\n");
        return;
    }

    int index = findContactIndex(addressBook, choice, search_term);
    if (index == -1)
    {
        char *check = (choice == 1) ? "Name" : (choice == 2) ? "Mobile No."
                                                             : "Mail_ID";
        printf("User with %s '%s' not found in your Contacts.\n", check, search_term);
        return;
    }

    printf("Contact Found:\n");
    printf("Name       : %s\n", addressBook->contacts[index].name);
    printf("Mobile No. : %s\n", addressBook->contacts[index].phone);
    printf("Email      : %s\n", addressBook->contacts[index].email);
}

int findContactIndex(AddressBook *addressBook, int choice, char *searchTerm)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        switch (choice)
        {
        case 1:
            if (strcmp(searchTerm, addressBook->contacts[i].name) == 0)
                return i;
            break;
        case 2:
            if (strcmp(searchTerm, addressBook->contacts[i].phone) == 0)
                return i;
            break;
        case 3:
            if (strcmp(searchTerm, addressBook->contacts[i].email) == 0)
                return i;
            break;
        }
    }
    return -1; // not found
}

void editContact(AddressBook *addressBook)
{
    // Define the logic for Editcontact
    char search_term[50];
    int found = 0, choice;

    printf("\n");
    printf("Contact you want to Edit By: (1)Name (2)Phone (3)Mail\n");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        GetValidName(search_term);
        break;

    case 2:
        GetValidMobile(search_term);
        break;

    case 3:
        GetValidMail(search_term);
        break;

    default:
        printf("Invalid choice.\n");
        return;
    }
    int index = findContactIndex(addressBook, choice, search_term);
    if (index == -1)
    {
        printf("Contact Not Found \n");
        return;
    }
    printf("\nContact Found:\n");
    printf("1. Name      : %s\n", addressBook->contacts[index].name);
    printf("2. Mobile No : %s\n", addressBook->contacts[index].phone);
    printf("3. Email     : %s\n", addressBook->contacts[index].email);

    int editchoice;
    printf("What do you want to edit?\n(1)Name (2)Mobile No. (3)Mail_ID\n");
    scanf("%d", &editchoice);

    switch (editchoice)
    {
    case 1:
        GetValidName(addressBook->contacts[index].name);
        break;

    case 2:
        GetValidMobile(addressBook->contacts[index].phone);
        break;

    case 3:
        GetValidMail(addressBook->contacts[index].email);
        break;

    default:
        printf("Invalid choice.\n");
        return;
    }
    saveContactsToFile(addressBook);
    printf("Contact updated successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
    // Define the logic for deletecontact

    char search_term[50];
    printf("Search the Contact you want to Edit.\n:");
    printf("Search By : (1)Name (2)Mobile No. (3)Mail_ID \n:");
    int choice;
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
    {
        GetValidName(search_term);
        break;
    }

    case 2:
    {
        GetValidMobile(search_term);
        break;
    }

    case 3:
    {
        GetValidMail(search_term);
        break;
    }
    default:
        printf("Invalid choice.\n");
        return;
    }

    int index = findContactIndex(addressBook, choice, search_term);
    if (index == -1)
    {
        char *check = (choice == 1) ? "Name" : (choice == 2) ? "Mobile No."
                                                             : "Mail_ID";
        printf("User with %s '%s' not found in your Contacts.\n", check, search_term);
        return;
    }

    printf("Contact Found:\n");
    printf("Name       : %s\n", addressBook->contacts[index].name);
    printf("Mobile No. : %s\n", addressBook->contacts[index].phone);
    printf("Email      : %s\n", addressBook->contacts[index].email);

    printf("Are you sure you want to Delete this contact?\n   Yes(Y/y)   NO(N/n)\n");
    char confirm;
    scanf(" %c", &confirm);
    if (confirm == 'Y' || confirm == 'y')
    {
        for (int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--;
        saveContactsToFile(addressBook);
        printf("Contact Deleted Successfully.\n");
    }
    else if (confirm == 'N' || confirm == 'n')
    {
        printf("Deletion cancelled.\n");
        return;
    }
    else
    {
        printf("Invalid Input.\n");
        return;
    }
}
