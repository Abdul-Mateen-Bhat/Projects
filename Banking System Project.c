//BANKING SYSTEM

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>  //for isalpha()

#ifdef _WIN32
    #include <conio.h>
#endif


//ACCOUNT_FILE points to the string next to it
const char* ACCOUNT_FILE = "accounts.dat";  //file where every account's info will be saved


typedef struct{
    char name[100];
    int acc_no;
    float balance;
}Account;


char get_character();   //used to get a character input from user in order to proceed
void clear_screen();    //clears the screen/terminal
int is_valid_name(const char* name);                     //checks that entered name has only spaces and letters
int is_duplicate_account(int acc_no,const char* name);   //checks whether entered account number or name already exists at the time of creating anew account
int input_acc_no();     //takes account number as input
float input_amount();   //takes amount of money as input
void create_account();  //creates a new account without allowing duplicate entries
void deposit_money();   //deposits money in an already existing account
void withdraw_money();  //withdraws money from an already existing account
void check_balance();   //checks current balance in an account
void fix_fgets(char*);  //replaces '\n' with '\0' at the end of an input string


int main()
{
    int choice;
    while(1){

        printf("===================================================\n");
        printf("Enter 0 to exit the Bank!\nPress any other key to continue.");

        char ch=get_character(); // we can use getchar also for non_windows
        if(ch=='0'){
            printf("\n\nClosing the Bank....\nThanks for you visit.\n");
            return 0;
        }

        clear_screen();
        printf("===============================\n");
        printf("*** Bank Management System ***\n");
        printf("===============================\n");
        printf("\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Check Balance");
        printf("\nEnter your choice: ");

        //ERROR HANDLING FOR SCANF
        char extra;
        if(scanf("%d%c",&choice,&extra)!=2 || extra!='\n'){
            printf("Invalid choice! Please enter a number(1-4)\n");
            while(getchar()!='\n');
            continue;
        }

        switch(choice){
        case 1:  //Create Account
            create_account();
            break;


        case 2:  //Deposit Money
            deposit_money();
            break;


        case 3:  //Withdraw Money
            withdraw_money();
            break;


        case 4:  //Check Balance
            check_balance();
            break;

        default:
            printf("Invalid choice! Please enter a number(1-4)\n");
            break;

        }
    }
    return 0;
}

char get_character()
{
    #ifdef _WIN32
        return getch(); //not typing return also working
    #else
        return getchar(); //not typing return also working
    #endif
}


void clear_screen()
{
    #ifdef _WIN32  //for windows
        system("cls");
    #else   // for other OS like macos, linux, etc
        system("clear");
    #endif
}


//Name validation (letter and spaces only allowed)
int is_valid_name(const char* name)  //returning 0 for invalid
{
    if(name==NULL || name[0]=='\0'){
        return 0;
    }
    int i;
    for(i=0;name[i]!='\0';i++){  //first going through the entire string and returning 0 immediately if condition is not satisfied
        if(!isalpha(name[i]) && name[i]!=' '){ //isplha will return non zero number if uppercase or lowercase letter
        return 0;
        }
    }
    return 1;
}


//Checking for duplicate accounts
int is_duplicate_account(int acc_no,const char* name)
{
    FILE *acc_file=fopen(ACCOUNT_FILE,"rb");
    if(acc_file==NULL){
        printf("\nUnable to open Account's File!\n");
        return 0;   // File doesn't exist, so no duplicates
    }

    Account temp; //accounts from the file will be copied here and compared one by one
    while(fread(&temp,sizeof(temp),1,acc_file)){
        if(temp.acc_no==acc_no || strcasecmp(temp.name,name)==0){ //strcasecmp is case insensitive
            fclose(acc_file);
            return 1;  // Duplicate found
        }
    }
    fclose(acc_file);
    return 0;  // No duplicate found

}


// Account Number Input with Validation
int input_acc_no() //returning 0 for invalid
{
    int acc_no;
    printf("Enter your account number: ");
    char extra;
    if(scanf("%d%c",&acc_no,&extra)!=2 || extra!='\n'){
        printf("Account number can only have numbers! Please try again.\n");
        while(getchar()!='\n');
        return 0;
    }

    if(acc_no<=0){
        return 0;
    }

    return acc_no;
}


// Amount Input with Validation
float input_amount() //returning 0 for invalid
{
    float money;
    char extra;
    if(scanf("%f%c",&money,&extra)!=2 || extra!='\n'){
            printf("Amount invalid! Please try again.\n");
            while(getchar()!='\n');
            return 0;
    }
    if(money<=0){
        return 0;
    }

    return money;
}


void create_account()
{
    FILE *acc_file = fopen(ACCOUNT_FILE,"ab+"); //we need to append new accounts to the end of the file
    if(acc_file==NULL){
        printf("\nUnable to open Account's File!\n");
        return;
    }

    Account acc;

// Outer loop for the entire account creation process(for cases where duplicate acc_no name is entered)
    while(1){
        //NAME VALIDATION (LETTERS AND SPACES ONLY ALLOWED)
        do{
            char buffer[100];  //temporary buffer for name input
            printf("\nEnter your name: ");
            fgets(buffer,sizeof(buffer),stdin);
            fix_fgets(buffer);
            if(!is_valid_name(buffer)){
                fclose(acc_file);
                printf("Invalid name! Please use only letters and spaces.\n");
                continue;
            }
            strncpy(acc.name, buffer, sizeof(acc.name) - 1);
            acc.name[sizeof(acc.name) - 1] = '\0';
            break;
        }while(1);


        // Account Number Input with Validation
        do{
            int acc_no=input_acc_no();
            if(acc_no==0){
                continue;
            }

            if(is_duplicate_account(acc_no,acc.name)){
                printf("Error: An account with this number or name already exists!\nPlease Re-Enter your credentials.\n");
                break;  // Break inner loop to get new name and acc_no as no return will be encountered after this
            }           //after breaking instructions after it will get executed but there arent any so while loop will run again

            // If we reach here, both name and account number are valid
            acc.acc_no=acc_no;
            acc.balance=0;
            printf("Name:       -%s-\nAccount no: -%d-\nBalance:    -%.2f-\n", acc.name, acc.acc_no, acc.balance);
            fwrite(&acc,sizeof(acc),1,acc_file);
            fclose(acc_file);

            printf("\nAccount created successfully!\n");
            return;
        }while(1);
    } //ending of while loop
}


void deposit_money()
{
    FILE *acc_file=fopen(ACCOUNT_FILE,"rb+");  //we have to read then overwrite the balance
    if(acc_file==NULL){
        printf("\nUnable to open Account's File!\n");
        return;
    }

    Account acc_deposit; //fread will put the data here

    // Account Number Input with Validation
    int acc_no;
    do{
        acc_no=input_acc_no();
        if(acc_no==0){
            continue;
        }
        break;
    }while(1);

    // Amount Input with Validation
    float money;
        do{
            printf("Enter amount of money to be deposited: ");
            money=input_amount();  //amt to be deposited
            if(money==0){
                continue;
            }
            break;
    }while(1);

    while(fread(&acc_deposit,sizeof(acc_deposit),1,acc_file)){  //read the file untill acc. no. matches and stores the structure one by one in acc_deposit replacing the previous as count is 1
        if(acc_deposit.acc_no==acc_no){  //cursor reaches at the end of this structure after reading this structure
            acc_deposit.balance += money; //adding money
            fseek(acc_file,-(long)sizeof(acc_deposit),SEEK_CUR);  //moving cursor to the start of this structure
            fwrite(&acc_deposit,sizeof(acc_deposit),1,acc_file);  //only overwrites this structure as count is 1
            fclose(acc_file);
            printf("\nSuccessfully deposited RS.%.2f New balance is Rs.%.2f\n",money,acc_deposit.balance);
            return;
        }
    }
    fclose(acc_file);
    printf("\nAccount no. %d not found in the records.\nPlease try again\n",acc_no);
}


void withdraw_money()
{
    FILE *acc_file=fopen(ACCOUNT_FILE,"rb+");
    if(acc_file==NULL){
        printf("\nUnable to open Account's File!");
        return;
    }

    Account acc_withdraw;

    // Account Number Input with Validation
    int acc_no;
    do{
        acc_no=input_acc_no();
        if(acc_no==0){
            continue;
        }
        break;
    }while(1);

    // Amount Input with Validation
    float money;
        do{
            printf("Enter amount of money to be withdrawn: ");
            money=input_amount();  //amt to be deposited
            if(money==0){
                continue;
            }
            break;
    }while(1);

    while(fread(&acc_withdraw,sizeof(acc_withdraw),1,acc_file)){
        if(acc_withdraw.acc_no==acc_no){

            if(money>acc_withdraw.balance){
                printf("Not enough balance. Current balance: %.2f\n",acc_withdraw.balance);
            }
            else{
                acc_withdraw.balance -= money;
                fseek(acc_file,-(long)sizeof(acc_withdraw),SEEK_CUR);
                fwrite(&acc_withdraw,sizeof(acc_withdraw),1,acc_file);
                fclose(acc_file);
                printf("\nSuccessfully withdrawn RS.%.2f New balance is Rs.%.2f\n",money,acc_withdraw.balance);
            }
        fclose(acc_file);
        return;
        }
    }
    fclose(acc_file);
    printf("\nAccount no. %d not found in the records.\nPlease try again\n",acc_no);
}


void check_balance()  //we can check initially with this function whether account has been created successfully without any logical errors
{
    FILE *acc_file=fopen(ACCOUNT_FILE,"rb"); //we only have to read the file in order to get the balance
    if(acc_file==NULL){
        printf("\nUnable to open Account's File!\n");
        return;
    }

    Account acc_read;  //fread will put the data here

// Account Number Input with Validation
    int acc_no;
    do{
        acc_no=input_acc_no();
        if(acc_no==0){
            continue;
        }
        break;
    }while(1);


    while(fread(&acc_read,sizeof(acc_read),1,acc_file)){  //reading all accounts until account number is matched and then printing the balance

//        printf("-%s-%d-%.2f-\n", acc_read.name, acc_read.acc_no, acc_read.balance); //DEBUGGING

        if(acc_read.acc_no==acc_no){
            printf("Your current balance is Rs.%.2f\n",acc_read.balance);
            fclose(acc_file);
            return;
        }
    }
    printf("\nAccount No.%d was not found.\nPlease try again.\n",acc_no);
    fclose(acc_file);


}


void fix_fgets(char* string)
{
    string[strcspn(string,"\n")]='\0';
}





























