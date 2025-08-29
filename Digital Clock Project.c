//DIGITAL CLOCK

#include<stdio.h>
#include<time.h>
#include<unistd.h> //for sleep function

void clear_screen();
void input_format(int*);
void fill_time(char*,size_t,int);
void fill_date(char*,size_t);


int main()
{
    char time[50];  //will be used to store formated time in string form
    char date[100]; ////will be used to store formated \date in string form
    int format;

    input_format(&format); //stores the value(1/2) in format variable


    while(1){
    fill_time(time,sizeof(time),format);
    fill_date(date,sizeof(date));
    clear_screen();

    printf("Current Time: %s\n",time);
    printf("Date: %s\n",date);
    sleep(1); //will sleep for 1 second

    }
    return 0;
}

void clear_screen()
{
    #ifdef _WIN32  //for windows
        system("cls");
    #else   // for other OS like macos, linux, etc
        system("clear");
    #endif
}

void input_format(int* format)
{
    printf("Enter Time Format:\n");
    printf("1. 24-HOUR Format\n");
    printf("2. 12-HOUR Format (default)\n"); //if user enters an value other than 1,2... 12 hour clock will be taken as default
    printf("Enter your choice(1/2): ");
    scanf("%d",format);
}

void fill_time(char* buffer,size_t size,int format) //buffer is the formal argument of time string
{
    time_t raw_time;
    struct tm* current; //will hold the different values of the local time(hour,min,sec,etc)

    time(&raw_time); //will store time in rawformat in the variable
    current = localtime(&raw_time);  //will return a struct tm containing all info of the local time

    if(format==1)
        strftime(buffer,size,"%H:%M:%S ",current); //we cannot use sizeof(buffer) as it will give us the size of a pointer
                                                // or we can directly write size as 50 and there would be no need to create a size variable
    else  //anything except 1 means 12 hour(default)
        strftime(buffer,size,"%I:%M:%S %p",current);

}

void fill_date(char* buffer,size_t size) //buffer is the formal argument of date string
{
    time_t raw_time;
    struct tm* current;

    time(&raw_time);
    current = localtime(&raw_time);

    strftime(buffer,size,"%A - %B,%d,%Y ",current);
}



