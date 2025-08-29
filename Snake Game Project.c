//SNAKE GAME

#include<stdio.h>
#include<conio.h>
#include<windows.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h>

#define HEIGHT 20
#define WIDTH 100

enum Direction{
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STOP
};
enum Direction dir;

int head_x,head_y;  //coordinates of snake's head (in the playing area) (wrt our decided height and width)
int food_x,food_y;  //coordinates of food
int score;  //will store score
int tail_length; //will store tail length
int tail_x[100]; // Stores X-coordinates of tail segments
int tail_y[100]; // Stores Y-coordinates of tail segments


HANDLE hStdin; // A handle (special variable) that represents the console input.
DWORD oldMode; // Stores the original terminal mode settings (so we can restore them later).


void set_terminal_attributes(); // Function to modify console settings.
void reset_terminal_attributes(); //Function to restore original console settings.
void gotoxy(int x,int y); //moves the cursor(alternate of clear_screen)
void hideCursor(); //hides cursor
void draw();
void setup();  //initially assigning head and food their coordinates
int input_available(); //Checks for input available from the keyboard
void input(); //calls inout_available and then moves the snake accordingly
void play_game();


int main()
{
    hideCursor();
    srand(time(NULL)); //for randomly placing food
    set_terminal_attributes();
    setup();

    while(1){
        draw();
        input();
        play_game();
        int sleep_time = 300;
        usleep(sleep_time);
    }

}

void setup()
{
    tail_length=0;
    score=0;

    //Snakes head in middle initially
    head_x = WIDTH/2;
    head_y = HEIGHT/2;

    //food randomly anywhere within the playing area
    food_x = rand() % WIDTH;
    food_y = rand() % HEIGHT;

    dir = UP; //initially stop
}

void play_game()
{
    int i;
    for(i=tail_length-1;i>0;i--){
        tail_x[i] = tail_x[i-1];  // Move each segment forwar
        tail_y[i] = tail_y[i-1];
    }
    tail_x[0] = head_x; // First tail segment moves to where head was
    tail_y[0] = head_y;


    switch(dir){
        case UP:
            head_y--;
            break;
        case DOWN:
            head_y++;
            break;
        case LEFT:
            head_x--;
            break;
        case RIGHT:
            head_x++;
            break;
        case STOP:
            //do nothing
            break;
    }


    //HANDLING WHEN HEAD REACHES BOUNDARY
    if(head_x < 0){
        head_x = WIDTH - 1;
    }
    if(head_x >= WIDTH){
        head_x = 0;
    }
    if(head_y < 0){
        head_y = HEIGHT - 1;
    }
    if(head_y >= HEIGHT){
        head_y = 0;
    }


    //TAIL INTERSECTION MEANS GAME ENDS
    for(i=0;i<tail_length;i++){  //checking if any part of the tail overlaps with the snake’s head.
        if(tail_x[i] == head_x && tail_y[i] == head_y){
            printf("\nYou Have Hit Your Tail!!");
            exit(0);
        }
    }

    //GIVING NEW COORDINATES TO FOOD AFTER THE SNAKE EATS IT
    if(head_x == food_x && head_y == food_y){
        score += 10;
        tail_length++;
        food_x = rand() % WIDTH;
        food_y = rand() % HEIGHT;
    }



}


void draw()
{
    gotoxy(0,0); //// Move cursor to the top-left instead of clearing
    printf("\t\t\t\t\tSnake Game\n");
    int i,j,k;

    //printing 1st row of the boundary
    for(i=0;i<WIDTH+2;i++){ //+2 as we need playing area to be equal to width (adding extra first and last #)
        printf("#");
    }

    //printing middle rows including boundary and playing area
    for(i=0;i<HEIGHT;i++){
        printf("\n#"); //first # (boundary)
        for(j=0;j<WIDTH;j++){

            if(i == head_y && j == head_x){ //if head found
                printf("O");
            }
            else if(i == food_y && j == food_x){ //if food found
                printf("F");
            }
            else
            {
                int tail_found=0;
                for(k=0;k<tail_length;k++){
                    if(tail_x[k] == j && tail_y[k] == i){
                        printf("o");
                        tail_found = 1;
                        break;
                    }
                }
                //if empty space
                if(!tail_found){
                    printf(" ");
                }
            }
        }
        printf("#"); //at last # (boundary)
    }
    printf("\n");

    //printing last row of the boundary
    for(i = 0; i < WIDTH + 2; i++){
        printf("#");
    }
    printf("\nSCORE: %d",score);
}

void input()
{
    if(input_available()){
        char ch = getchar(); //takes that input from buffer immediately
        switch(ch){
        case 'a':
            if (dir != RIGHT) dir = LEFT;  // Prevent 180-degree reversal
            break;
        case 's':
             if (dir != UP) dir = DOWN;
            break;
        case 'd':
            if (dir != LEFT) dir = RIGHT;
            break;
        case 'w':
            if (dir != DOWN) dir = UP;
            break;
        case 'x': //to end game

             exit(0);  //triggering atexit present in set_terminal_attributes
            break;
        default: //do nothing if anything else or input buffer is empty
            break;

        }
    }
}

int input_available()
{
    return _kbhit(); // Returns nonzero if a key was pressed, otherwise 0
}

void set_terminal_attributes()
{
    hStdin = GetStdHandle(STD_INPUT_HANDLE);  //Retrieves the input handle for the console (needed to modify input behavior).
    GetConsoleMode(hStdin,&oldMode); //Stores current console mode in oldMode.
    atexit(reset_terminal_attributes); //Registers reset_terminal_attributes() to automatically run when the program exits.

    DWORD newMode = oldMode; //Creates a new mode setting based on oldMode.
    newMode &= ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT); //ENABLE_ECHO_INPUT → Stops the terminal from displaying user input.
                                                        //ENABLE_LINE_INPUT → Disables line buffering (input is processed immediately).

    SetConsoleMode(hStdin,newMode); //Applies the modified settings to the terminal.
}

void reset_terminal_attributes()
{
    SetConsoleMode(hStdin,oldMode); // Restore original console mode
}

void gotoxy(int x,int y)
{
    COORD coord = {x,y}; //coordinates
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(consoleHandle, &cursorInfo);  // Get current cursor settings
    cursorInfo.bVisible = FALSE;  // Hide cursor
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);  // Apply changes
}













