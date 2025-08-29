#include<stdio.h>
#include<conio.h>
#include<string.h>

#define MAX_USERS 10  //maximum number of users that can be registered at a time
#define CREDENTIAL_LENGTH 30 //maximum length of username and password


typedef struct{
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
}User;


User users[MAX_USERS]; //array of structures that will hold the login info of all registered accounts
int user_count=0;  //initially 0 user registered .. it will get incremented as new users register


void register_user(); //for registration of a new user
int login_user();  //for logging in of an existing user //will return user index(index in users array)
void input_credentials(char*,char*); //takes username and password at the time of registration
void fix_fgets(char*);  //will replace \n with \0


int main()
{
    int option;
    int user_index;   //holds the index in the users array
    while(1){
        printf("\nWelcome to User Management ");
        printf("\n1. Register");
        printf("\n2. Login");
        printf("\n3. Exit");
        printf("\nPlease select an option: ");

        //ERROR HANDLING FOR SCANF()
        char extra;
        if(scanf("%d%c", &option, &extra) != 2 || extra != '\n') { //scanf returns no. of values read by it but if a character will be given first in the input scanf will return 0 or EOF so buffer will get cleared
                                                                   //extra will read one character only and if thats not \n buffer will get cleared
            printf("Invalid input.Please enter a number (1-3)!\n"); //if some input is including characters
            while(getchar()!='\n'); //clear the input buffer completely
            continue;  //Restart loop,skipping the rest of this iteration (switch case gets skipped)
        }



        switch(option){
            case 1:  //registration
                register_user();
                break;


            case 2: //login
                user_index=login_user();  //storing the index returned by login function
                if(user_index>=0){
                printf("Logging in....");
                printf("\nLogin Successful! Welcome, %s!\n",users[user_index].username);
                }
                else{
                printf("Login Failed! Incorrect username or password.\n");
                }
                break;


            case 3: //exit
                printf("Exiting Program...\n");
                return 0;

            default:
                printf("Invalid input.Please enter a number (1-3)!\n");  //if an integer is entered other than 1,2,3.
                break;

        }
    }
}


void register_user()
{
    if(user_count==MAX_USERS){
        printf("\nMaximum %d registrations possible. No more registrations allowed!!!\n",MAX_USERS);
        return;
    }

    printf("\nRegister a new user:\n");
    int new_index=user_count; //firstly user count is 0 then then after its increment new index will each hold the untouched user count
                             // basically its holding the index for the users array
    input_credentials(users[new_index].username,users[new_index].password);
    printf("Registration Successful!\n");
    user_count++; //incrementing

}


int login_user()
{
    //creating temp strings to compare the actual and if both match correctly then login is successful
    char temp_username[CREDENTIAL_LENGTH];
    char temp_password[CREDENTIAL_LENGTH];

    input_credentials(temp_username,temp_password);

    int i;
    for(i=0;i<user_count;i++)
    if(strcmp(temp_username,users[i].username)==0 &&
            strcmp(temp_password,users[i].password)==0){  //comparing each the temp_username will every actual username and if matched then comparing the temp_password to password of the actual username's password
    return i;   //returning index of correct match
    }

    return -1;
}


void input_credentials(char* username,char* password)
{
    printf("Enter Username: ");
    fgets(username,CREDENTIAL_LENGTH,stdin);
    fix_fgets(username);

    printf("Enter Password(masked): ");

    //MASKING OF PASSWORD
    char ch;
    int i=0;
    while((ch=getch())!=13 && i<CREDENTIAL_LENGTH-1){  //13:ascii of enter  //CREDENTIAL_LENGTH-1  to leave space for null character
        if(ch=='\b'){ // handling of backspace
            if(i>0){  // so that we cant delete the printed statement("Enter Password(masked): ")
            i--;  //moving back one space
            printf("\b \b");  // \b means backspace
            }
        }
        else{
        password[i++]=ch;
        printf("*");
        }
    }
    password[i]='\0';
    printf("\n");
}


void fix_fgets(char* string)
{
    string[strcspn(string,"\n")]='\0';
}



