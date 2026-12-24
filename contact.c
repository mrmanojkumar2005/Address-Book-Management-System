#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
int matchedIndex[MAX_CONTACTS];
int matchCount = 0;

void listContacts(AddressBook *addressBook) 
{
        printf("------------------------------------------------------------------------------------------------\n");
        printf("%-5s | %-30s | %-15s | %-40s\n", "S.no", "Name", "Phone", "Email");
        printf("------------------------------------------------------------------------------------------------\n");
        for(int i = 0; i < addressBook->contactCount; i++) 
        {
            printf("%-5d | %-30s | %-15s | %-40s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        for(int i = 0; i < addressBook->contactCount-1; i++)
          {
            for(int j = 1; j < addressBook->contactCount-i-1; j++) {
                if(strcmp(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone) >0) {//here we are comparing phone numbers
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                 
                }
            }
            
        }
         printf("------------------------------------------------------------------------------------------------\n");
}
    
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
//-------------------------------------------NAME VALIDATION function------------------------------------
int validatename(char name[])
{
    int i=0;
    if(name[0]=='\0')
    return 0;
    //check the name is above 3 character...

    if(strlen(name)<3)
    {
        printf("\n");
        printf("->Name should be above 3 character.\n");
        return 0;
    }
    //checking the name has any special punctuation characters
    for(i=0;name[i]!='\0';i++)
    {
        if(ispunct(name[i]))
        {
            printf("\n");
            printf("->Special punctuation characters should not use in Name\n");
            return 0;
            break;
        }
    }
    //check the name has only space and character...
    for(i=0;name[i]!='\0';i++)
    {
        if(isdigit(name[i]))
        {
            printf("\n");
            printf("->Name should have only character and space.\n");
            return 0;
            break;
            
        }
    }
    for(i=0;name[i]!='\0';i++)
    {
        if(isdigit(name[i]))
        {
            printf("\n");
            printf("->Name should have only character and space.\n");
            return 0;
            break;
        }
    }
    return 1;
}
 //-----------------------------------------phone validation function-------------------------------------------
 int validatephone(char phone[],AddressBook *addressBook)
 {
    int i=0;
    //the number should be in digit...
    for(i=0;phone[i]!='\0';i++)
    {
        if(!isdigit(phone[i]))
        {
            printf("\n");
            printf("->Enter only number.\n");
            return 0;
        }
    }
    //number should have only 10 digit...
    if(strlen(phone)!= 10)
    {
    printf("->phone number should have 10 digit.\n");
    return 0;
    }
    //the digit should be in 6 - 9...
    if(phone[0] < '6' || phone[0] >'9')
    {
        printf("->Phone number should start with 6, 7, 8 or 9.\n");
        return 0;
    }
    //check if number is already in the addressbook are not....
    for(i=0;i<addressBook -> contactCount;i++)
    {
        if(strcmp(phone,addressBook->contacts[i].phone) == 0)
        {
           printf("->Entered number is already present.\n");
            return 0;
        }
    }
    return 1;
}
//----------------------------------------email validation function--------------------------------------
int validateemail(char email [])
{
    int i=0,dot=-1,at=-1;
    int leng=(strlen(email));
    //first letter should be character...
    if(isdigit(email[0]))
    {
        printf("->email should start with character\n");
    }
    for(i=0;i<leng;i++)
    {
    if(isupper(email[i]))
    {
        printf("->letter should be in small character\n");
        return 0;
        break;
    }
    }
    //find @ and . 
    for(i=0;i<leng;i++)
        {
            if(email[i]=='@')
            {
                at=i;
            }
            if(email[i]=='.')
            {
                dot=i;
            }
        }
    //@ and . must be there...
    if(dot==-1 || at==-1)
    {
        printf("->'@' and '.' must be in email\n");
        return 0;
    }
    // . must come after the @
    if(dot < at)
    {
        printf("->'.' should be after the  '@'\n");
        return 0;
    }
    //must end with .com..
    if(strcmp(&email[dot],".com")!=0)
    {
        printf("->email must end with .com\n");
        return 0;
    }
   // between @ and . only small letter
    for(i=at+1;i<dot;i++)
    {
        if(!islower(email[i]) || (isdigit(email[i])))
        {
            printf("->email must have only small letter in between '@' and '.'\n");
            return 0;
        }
    }
    if(email[0]=='@')
    {
        printf("->email should have some name before @gamil.com\n");
        return 0;
    }
return 1;
}
void createContact(AddressBook *addressBook)
{
    int attempt=3;
    // Check whether maximum contact limit is reached
    if(addressBook->contactCount >= 100)
    {
        printf("->contact is full\n");
    }
    else
    {
    // Get name from the user into temporary storage
    // Get phone number from the user into temporary storage
    // Get email ID from the user into temporary storage
    char name[50];
    char phone[20];
    char email[50];
    // ..................................................Validate the name...................................................
    while(attempt>0)
    {
    printf("Enter the name: ");
    scanf(" %[^\n]",name);
    if(validatename(name))
    {
        break;
    }
    attempt--;
    if(attempt > 0)
    {
        printf("\n");
    printf("--<you have only %d attempts more>--\n\n",attempt);
    }
    }
    if(attempt == 0)
    {
        printf("\n");
        printf("-------------------------->Maximum attempts reached<--------------------------\n\n");
        return;
    }
    // .....................................................Validate the phone number.....................................
     attempt=3;
     while(attempt>0)
    {
    printf("Enter the phone: ");
    scanf(" %[^\n]",phone);
    if(validatephone(phone,addressBook))
    {
        break;
    }
    attempt--;
    if(attempt > 0)
    {
    printf("\n");
    printf("--<you have only %d attempts more>--\n\n",attempt);
    }
    }
    if(attempt == 0)
    {
        printf("\n");
        printf("-------------------------->Maximum attempts reached<--------------------------\n\n");
        return;
    }
    // .......................................................Validate the email ID......................................
    attempt=3;
     while(attempt>0)
    {
    printf("Enter the email: ");
    scanf(" %[^\n]",email);
    if(validateemail(email))
    {
        break;
    }
    attempt--;
    if(attempt > 0)
    {
     printf("\n");
    printf("--<you have only %d attempts more>--\n\n",attempt);
    }
    }
    if(attempt == 0)
    {
        printf("\n");
        printf("-------------------------->Maximum attempts reached<--------------------------\n\n");
        return;
    }
    // Add the validated name, phone number and email ID
    // to the current contact in the address book
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    // Display "Contact Created Successfully"
        printf("------------------------<Contact Created Successfully>------------------------\n");
    // Increment contact count
    addressBook->contactCount++;
    // STOP
    }
}

void searchContact(AddressBook *addressBook) 
{
    int choice;
    printf("1.Search by name\n");
    printf("2.Search by phone\n");
    printf("3.Search by email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    printf("Choice = %d\n", choice); 
    int found=0;
    matchCount=0;//calling global variable beacause we are using it in other functions
    switch(choice)
    {
        case 1:
            char name[50];
            printf("Enter the name: ");
            scanf(" %[^\n]", name);
            found=0;//calling global variable beacause we are using it in other functions using as a flag
            printf("------------------------------------------------------------------------------------------------\n");
            printf("%-5s | %-30s | %-15s | %-40s\n", "S.no", "Name", "Phone", "Email");
            printf("------------------------------------------------------------------------------------------------\n");
            for(int i=0;i<addressBook->contactCount;i++){
                if(strstr(addressBook->contacts[i].name, name)!=NULL)//here we are comparing names even if it is not case sensitive and also search for substring
                {
                    matchedIndex[matchCount]=i;//here  we are storing the index of matched contact becuase we are using it in other functions called by deleteContact
                    printf("%-5d | %-30s | %-15s | %-40s\n", matchCount+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    found=1;
                    matchCount++; //calling global variable beacause we are using it in other functions
                    // break;
                    // return i;
                }
            }
            if(found==0)
            {
            printf("------------------------------------->Contact not found<----------------------------------------\n");
            matchCount=0;
            }
            printf("------------------------------------------------------------------------------------------------\n");
    
            break;

        case 2:
            char phone[20];
            printf("Enter the phone number: ");
            scanf("%s", phone);
            found=0;
            printf("------------------------------------------------------------------------------------------------\n");
            printf("%-5s | %-30s | %-15s | %-40s\n", "S.no", "Name", "Phone", "Email");
            printf("------------------------------------------------------------------------------------------------\n");
            for(int i=0;i<addressBook->contactCount;i++){
                if(strstr(addressBook->contacts[i].phone, phone) != NULL)
                {
                printf("%-5d | %-30s | %-15s | %-40s\n", matchCount+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

                    found=1;
                    matchCount++;
                    // return i;
                }
                }
            if(found==0)
            {
            printf("------------------------------------->Contact not found<----------------------------------------\n");
            matchCount=0;
            }
            printf("------------------------------------------------------------------------------------------------\n");
            break;

        case 3:
            char email[50];
            printf("Enter the email: ");
            scanf("%s", email);
            found=0;
            printf("------------------------------------------------------------------------------------------------\n");
            printf("%-5s | %-30s | %-15s | %-40s\n", "S.no", "Name", "Phone", "Email");
            printf("------------------------------------------------------------------------------------------------\n");
            for(int i=0;i<addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].email, email) != NULL)
                {
                     matchedIndex[matchCount] = i;
                printf("%-5d | %-30s | %-15s | %-40s\n", matchCount+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

                    found=1;
                    matchCount++;
                    // return i;
                }
            }
            if(found==0)
            {
            printf("------------------------------------->Contact not found<----------------------------------------\n");
            matchCount=0;
            }
            printf("------------------------------------------------------------------------------------------------\n");
            break;

        default:
            printf("---------------------------------------<Invalid Choice>-----------------------------------------\n");
    }
}
void editContact(AddressBook *addressBook)
{
/* Define the logic for Editcontact */
    int attempts=3;
    searchContact(addressBook);// we should call searchContact function before editContact because we are using matchCount and matchedIndex in editContact as well we should search first
     if(matchCount==0)
    {
        return;
    }
    int serial;//serail is used to choose which contact we want to edit
      printf("Enter the serial number of the contact to Edit: \n");
    scanf("%d", &serial);
    int index=matchedIndex[serial-1];//here we are storing the index of matched contact becuase we are using it in other functions called by editContact 
    int choice;
    printf("1.Edit name\n");
    printf("2.Edit phone\n");
    printf("3.Edit email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
       switch(choice)
{
    case 1:
    {
        char name[50];
        attempts = 3;

        while(attempts > 0)
        {
            printf("Enter the name: ");
            scanf(" %[^\n]", name);

            if(validatename(name))
            {
                strcpy(addressBook->contacts[index].name, name);//here we are updating the name in the contact by using index which we got from searchContact by using matchedIndex
                printf("----------------------------->Name updated successfully<---------------------------------\n");
                break;
            }
                printf("---------------------------------->Invalid name<-----------------------------------------\n");
            attempts--;
        }

        if(attempts == 0)
        {
            printf("---------------------------------->Contact updation failed<----------------------------------\n");
            return;
        }

        break;
    }

    case 2:
    {
        char phone[20];
        attempts = 3;

        while(attempts > 0)
        {
            printf("Enter the phone number: ");
            scanf("%s", phone);

            if(validatephone(phone, addressBook))
            {
                strcpy(addressBook->contacts[index].phone, phone);//here we are updating the phone in the contact by using index which we got from searchContact by using matchedIndex
                printf("----------------------------->Phone updated successfully<---------------------------------\n");
                break;
            }

                printf("------------------------------->Invalid phone number<-------------------------------------\n");
            attempts--;
        }

        if(attempts == 0)
        {
                printf("------------------------------->Contact updation failed<----------------------------------\n");
            return;
        }
        break;
    }

    case 3:
    {
        char email[50];
        attempts = 3;

        while(attempts > 0)
        {
            printf("Enter the email: ");
            scanf("%s", email);

            if(validateemail(email))
            {
                strcpy(addressBook->contacts[index].email, email);//here we are updating the email in the contact by using index which we got from searchContact by using matchedIndex
                 printf("----------------------------->Email updated successfully<---------------------------------\n");
                break;
            }

                 printf("----------------------------------->Invalid email<----------------------------------------\n");
            attempts--;
        }

        if(attempts == 0)
        {
                printf("-------------------------------->Contact updation failed<----------------------------------\n");
            return;
        }

        break;
    }

    default:
        printf("----------------------------------------------->Invalid Choice<------------------------------------\n");
}
}
void deleteContact(AddressBook *addressBook)
{
	searchContact(addressBook);// we should call searchContact function before deleteContact because we are using matchCount and matchedIndex in deleteContact as well we should search first
    if(matchCount==0)
    {
        return;
    }
    int serial;//serail is used to choose which contact we want to delete
  printf("Enter the serial number of the contact to delete: \n");
    scanf("%d", &serial);

    int index=matchedIndex[serial-1];
    for(int i=index;i<addressBook->contactCount-1;i++){
        addressBook->contacts[i]=addressBook->contacts[i+1];//here we are deleting the contact by using index which we got from searchContact by using matchedIndex
    }
    addressBook->contactCount--;//here we are decrementing the contact count because we are deleting the contact
    printf("----------------------------------------->Contact deleted successfully<-------------------------------\n");
}
