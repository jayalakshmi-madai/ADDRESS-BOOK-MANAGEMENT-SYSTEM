#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


int index_array[5] = {-1};

//FOR NAME VALIDATION
int name_val(char name[])
{
    int i;
    int count = 0;

    //CHECK FOR ALPHABETS AND SPACES
    for (i = 0; name[i] != '\0'; i++)
    {
        if ((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z'))
            count++;
        else if (name[i] == ' ')
        {
            if(name[i+1] == ' ')
            {
                printf("Error Message : Name should not have more than one spaces\n");
                return 0;
            }
        }
        else
        {
            printf("Error Message : Name should contain only alphabets\n");
            return 0;
        }
    }

    //CHECK ALPHABET COUNT >3
    if (count < 3)
    {
        printf("Error Message : Name must contain at least 4 characters\n");
        return 0;
    }
    return 1;
}

int phone_val(char phone[])
{
    int i;
    //CHECK IF FIRST NUMBER IS BETWEEN 6 AND 9
    if (phone[0] < '6' || phone[0] >= '9' && (phone[0] >= '0' && phone[0] < '9'))
    {
        printf("Error Message : First digit must be between 6 and 9!\n");
        return 0;
    }
    //CHECK IF THE PHONE NUMBERS ONLY CONTAIN DIGITS
    for (i = 0; phone[i] != '\0'; i++)
    {
        if (!(phone[i] >= '0' && phone[i] <= '9'))
        {
            printf("Error Message : Only digits are allowed!\n");
            return 0;
        }
    }

    //PHONE NUMBER LENGTH = 10
    if (strlen(phone) != 10)
    {
        printf("Error Message : Phone number must contain exactly 10 digits!\n");
        return 0;
    }

    return 1;
}

int email_val(char email[])
{
    int i;
    int atCount = 0;
    int dotCount = 0;
    int atPosition = -1;
    int dotPosition = -1;

    //CHECK CHARACTERS
    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
        {
            atCount++;
            atPosition = i;
        }
        else if (email[i] == '.')
        {
            dotCount++;
            dotPosition = i;
        }
        else if (!(email[i] >= 'a' && email[i] <= 'z') && !(email[i] >= '0' && email[i] <= '9'))
        {
            printf("Error Message : Email should contain only Lowercase and Digits\n");
            return 0;
        }
    }

    //ONLY ONE '@'
    if (atCount == 0)
    {
        printf("Error Message : Missing @\n");
        return 0;
    }
    //MULTIPLE '@' CHECK
    if (atCount > 1)
    {
        printf("Error Message : Multiple @ symbols are not allowed\n");
        return 0;
    }

    //ONE '.' CHECK
    if (dotCount == 0)
    {
        printf("Error Message : Missing . symbol\n");
        return 0;
    }

    //MULTIPLE '.' CHECK
    if (dotCount > 1)
    {
        printf("Error Message : Multiple . symbols are not allowed\n");
        return 0;
    }

    //'.' AFTER '@' CHECK
    if (dotPosition < atPosition)
    {
        printf("Error Message : Invalid email format!\n '.' should come after the '@'\n");
        return 0;
    }

    //MIN ONE CHAR BETWEEN '.' AND '@'
    if (dotPosition == atPosition + 1)
    {
        printf("Error Message : There must be at least one character between @ and .\n");
        return 0;
    }

    //END WITH .COM CHECK
    if (strcmp(&email[dotPosition], ".com") != 0)
    {
        printf("Error Message : Email must end with .com\n");
        return 0;
    }

    return 1;
}

void listContacts(AddressBook *addressBook) 
{
    int i;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0; // Initialize contact count

    loadContactsFromFile(addressBook); //load saved contacts

}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    int i, unique;
    int attempt;

    // Check if Address Book is full
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is full.\n");
        return;
    }

    // ---------------- NAME ----------------

    attempt = 0;

    printf("Enter the name: ");

    while (1)
    {
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);

        if (name_val(addressBook->contacts[addressBook->contactCount].name))
        {
            break;
        }

        attempt++;

        if (attempt == 3)
        {
            printf("3 invalid attempts. Program exited!\n");
            exit(0);
        }

        printf("Please Re-Enter Name: ");
    }


    // ---------------- PHONE ----------------

    attempt = 0;

    printf("Enter phone number: ");

    while (1)
    {
        unique = 1;

        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].phone);

        if (!phone_val(addressBook->contacts[addressBook->contactCount].phone))
        {
            attempt++;

            if (attempt == 3)
            {
                printf("3 invalid attempts. Program exited!\n");
                exit(0);
            }

            printf("Please Re-Enter Phone Number: ");
            continue;
        }

        // Check duplicate phone number
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone,
                       addressBook->contacts[addressBook->contactCount].phone) == 0)
            {
                printf("Error Message : Phone number already exists\n");
                printf("Please Re-Enter Phone Number: ");
                unique = 0;
                break;
            }
        }

        if (unique)
        {
            break;
        }
    }


    // ---------------- EMAIL ----------------

    attempt = 0;

    printf("Enter email: ");

    while (1)
    {
        unique = 1;

        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].email);

        if (!email_val(addressBook->contacts[addressBook->contactCount].email))
        {
            attempt++;

            if (attempt == 3)
            {
                printf("3 invalid attempts. Program exited!\n");
                exit(0);
            }

            printf("Please Re-Enter Email: ");
            continue;
        }

        // Check duplicate email
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email,
                       addressBook->contacts[addressBook->contactCount].email) == 0)
            {
                printf("Error Message : Email already exists\n");
                printf("Please Re-Enter Email: ");
                unique = 0;
                break;
            }
        }

        if (unique)
        {
            break;
        }
    }


    // Increase contact count
    addressBook->contactCount++;

    printf("\nContact created successfully!\n");
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int op, i, j = 0;

    // Reset index_array
    for (i = 0; i < 5; i++)
    {
        index_array[i] = -1;
    }

    printf("\t-------Contact Search------\n");
    printf("Search contact by:\n1. Name\n2. Phone\n3. Email\n4. Exit\n");
    scanf("%d", &op);

    char str[30];

    switch(op)
    {
        case 1:
            printf("Enter the name: ");

            while(1)
            {
                scanf(" %[^\n]", str);

                if(name_val(str))
                {
                    for(i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcmp(addressBook->contacts[i].name, str) == 0)
                        {
                            index_array[j] = i;

                            printf("\nContact %d\n", i+1);
                            printf("Name  : %s\n", addressBook->contacts[i].name);
                            printf("Phone : %s\n", addressBook->contacts[i].phone);
                            printf("Email : %s\n", addressBook->contacts[i].email);

                            j++;
                        }
                    }

                    // Check AFTER searching all contacts
                    if(j == 0)
                    {
                        printf("\nError Message : No contact found with the name\n");
                    }

                    break;
                }
                else
                {
                    printf("Please Re-Enter Name: ");
                }
            }
            break;


        case 2:
            printf("Enter the Phone Number: ");

            while(1)
            {
                scanf(" %[^\n]", str);

                if(phone_val(str))
                {
                    for(i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcmp(addressBook->contacts[i].phone, str) == 0)
                        {
                            index_array[j] = i;

                            printf("\nContact %d\n", i);
                            printf("Name  : %s\n", addressBook->contacts[i].name);
                            printf("Phone : %s\n", addressBook->contacts[i].phone);
                            printf("Email : %s\n", addressBook->contacts[i].email);

                            j++;
                        }
                    }

                    if(j == 0)
                    {
                        printf("\nError Message : No contact found with the phone number\n");
                    }

                    break;
                }
                else
                {
                    printf("Please Re-Enter Phone Number: ");
                }
            }
            break;


        case 3:
            printf("Enter the email: ");

            while(1)
            {
                scanf(" %[^\n]", str);

                if(email_val(str))
                {
                    for(i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcmp(addressBook->contacts[i].email, str) == 0)
                        {
                            index_array[j] = i;

                            printf("\nContact %d\n", i);
                            printf("Name  : %s\n", addressBook->contacts[i].name);
                            printf("Phone : %s\n", addressBook->contacts[i].phone);
                            printf("Email : %s\n", addressBook->contacts[i].email);

                            j++;
                        }
                    }

                    if(j == 0)
                    {
                        printf("\nError Message : No contact found with the email\n");
                    }

                    break;
                }
                else
                {
                    printf("Please Re-Enter email: ");
                }
            }
            break;


        case 4:
            printf("Program Exited Successfully!\n");
            break;

        default:
            printf("Invalid option!\n");
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    searchContact(addressBook);

    if (index_array[0] == -1)
        return;

    int search_index, i, option, flag = 0;

    printf("Enter the index of the Contact to Edit : \n");

    // loop until proper index written
    while(1)
    {
        scanf("%d", &search_index);
        i = search_index-1;

        for(int j = 0; j < 5; j++)
        {
            if(i == index_array[j])
            {
                flag = 1;

                char edit_string[30];

                printf("1.Edit Name: \n2.Edit Phone Number\n3.Edit email\n\nChoose: ");
                scanf("%d", &option);

                switch(option)
                {
                    case 1:
                        printf("Enter the name: ");

                        // run loop continuously until the correct input
                        while(1)
                        {
                            scanf(" %[^\n]", edit_string);

                            if(name_val(edit_string))
                            {
                                strcpy(addressBook->contacts[i].name, edit_string);
                                break;
                            }
                            else
                            {
                                printf("Please Re-Enter the name: ");
                            }
                        }
                        break;

                    case 2:
                        printf("Enter the Phone Number: ");

                        // run loop continuously until the correct input
                        while(1)
                        {
                            scanf(" %[^\n]", edit_string);

                            if(phone_val(edit_string))
                            {
                                strcpy(addressBook->contacts[i].phone, edit_string);
                                break;
                            }
                            else
                            {
                                printf("Please Re-Enter the name: ");
                            }
                        }
                        break;

                    case 3:
                        printf("Enter the email: ");

                        // run loop continuously until the correct input
                        while(1)
                        {
                            scanf(" %[^\n]", edit_string);

                            if(email_val(edit_string))
                            {
                                strcpy(addressBook->contacts[i].email, edit_string);
                                break;
                            }
                            else
                            {
                                printf("Please Re-Enter the name: ");
                            }
                        }
                        break;

                    default:
                        printf("Program Exited!");
                        break;
                }

                break;
            }
        }

        // Moved outside the for loop
        if(flag == 0)
        {
            printf("\n\nEnter the index shown in the teminal: ");
        }
        else
        {
            break;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    searchContact(addressBook);

    if (index_array[0] == -1)
        return;

    int i;
    char confirm;
    int flag = 0;

    printf("\nEnter the index of the contact to delete: ");

    while (1)
    {
        scanf("%d", &i);
        i=i-1;

        for (int j = 0; j < 5; j++)
        {
            if (i == index_array[j] && i != -1)
            {
                flag = 1;
                break;
            }
        }

        if (flag == 0)
        {
            printf("Please re-enter the index shown on the screen: ");
        }
        else
        {
            printf("Are you sure you want to delete this contact? (y/n): ");
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y')
            {
                for (int k = i; k < addressBook->contactCount - 1; k++)
                {
                    addressBook->contacts[k] = addressBook->contacts[k + 1];
                }

                addressBook->contactCount--;

                printf("Contact Deleted Successfully!\n");
            }
            else
            {
                printf("Contact deletion cancelled.\n");
            }

            break;
        }
    }
  
}