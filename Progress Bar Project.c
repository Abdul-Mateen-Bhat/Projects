//PROGRESS BAR

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h> //for sleep()
#include<time.h>  //for time()..used for generating random numbers

const int BAR_LENGTH=100;

typedef struct{
    int id;  //task number
    int progress;  //progress in percentage
    int step;  //increment in progress after each second
}TASK;

void clear_screen();
void print_bar(TASK task);

int main()
{
    const int max_tasks; //number of tasks
    printf("Enter Number of Tasks: ");
    scanf("%d",&max_tasks);
    TASK task[max_tasks]; //array of struct of tasks
    srand(time(NULL)); //seeding rand

    int i;
    for(i=0;i<max_tasks;i++){  //initializing the values in each task

        task[i].id=i+1;
        task[i].progress=0;
        task[i].step= (rand()%25)+1;  //range of step 1-25
    }

    int all_tasks_completed;  //flag to stop the loop
    while(all_tasks_completed!=1){ //until all are incomplete while loop will run
        all_tasks_completed=1;  //considering all are complete initially
        clear_screen();
        for(i=0;i<max_tasks;i++){ //incrementing progress of all tasks once at the same time
            task[i].progress+=task[i].step;

            if(task[i].progress>100){
                task[i].progress=100;
            }
            else if(task[i].progress<100){
                all_tasks_completed=0;  //means the specific task is incomplete so while loop will run again
            }

            print_bar(task[i]);  //printing all tasks at the same time once
        }
            sleep(1);  //sleep for one second and if while loop has to continue then clear screen and continue

    }
    printf("All Tasks Completed.");
    return 0;

}

void clear_screen()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif // _WIN32
}


void print_bar(TASK task)
{
    int bars_to_show = (task.progress*BAR_LENGTH)/100;
    int i;
    printf("TASK %2d: [",task.id);
    for(i=0;i<BAR_LENGTH;i++){
        if(i<bars_to_show)
            printf("=");
        else
            printf(" ");
    }
    printf("] %d%%\n",task.progress);

}
