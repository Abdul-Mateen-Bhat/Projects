//TIC TAC TOE

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#ifdef _WIN32
    #include <conio.h>
#endif

#define BOARD_SIZE 3
#define X 'X'
#define O 'O'


typedef struct{
    int player_1;
    int player_2;
    int computer;
    int draw;
}Score;

Score score = {.player_1=0, .player_2=0, .computer=0, .draw=0}; //Initializing all scores to 0

char get_character();
void clear_screen();
void input_game_mode();
void input_difficulty();
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
int check_win(char board[BOARD_SIZE][BOARD_SIZE],char player);
int check_draw(char board[BOARD_SIZE][BOARD_SIZE]);
void play_game();
void player_move(char board[BOARD_SIZE][BOARD_SIZE],char player);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);
int invalid_move(char board[BOARD_SIZE][BOARD_SIZE],int row,int col);
void fix_fgets(char*);


char game_mode; //2 player pr vs computer
char difficulty; // 1 or 2


int main()
{
    srand(time(NULL)); //for deciding who'll get the first try
    input_game_mode();
    if(game_mode == '1'){
        input_difficulty();
    }
    while(1){
        play_game();  //game starts
        printf("\nPress any key to play again.\nPress 0 to exit!"); //after one game is finished
        char choice=get_character();
        if(choice == '0'){
            break;
        }
    }
    printf("\n\nThanks for playing\nHope to see you soon.\n");
    printf("---------------------------------------------\n");
    return 0;
}

void play_game()
{
    char board[BOARD_SIZE][BOARD_SIZE] = {  //3x3 character array (It will contain 'O' , 'X' , ' ')
        {' ',' ',' '},
        {' ',' ',' '},
        {' ',' ',' '},
        };
    char current_player= rand() % 2 == 0 ? X : O; //selecting random player to start the game



    print_board(board);  //initially printing the board
    while(1){

        if(current_player == X){ //for X
            player_move(board,X);  // X choses his move
            if(check_win(board,X)){ //if X wins game ends..incrementing his score and returning to main
                score.player_1++;
                print_board(board);  //updating board in case of win
                if(game_mode == '1')
                    printf("\nYou got Lucky this time\n");
                else
                    printf("Player X Wins.");

                break; //when winner declared then only breaks
            }
            if(check_draw(board)){
                score.draw++;
                print_board(board);
                printf("\nIt's a Draw!\n");
                break;
            }
            print_board(board); //updating board in case game is still in pregress
            current_player = O; //changing current player for next turn
        }


        if(game_mode == '2'  && current_player == O){ //Vs Friend
            player_move(board,O);
            if(check_win(board,O)){
                score.player_2++;
                print_board(board);
                printf("Player O Wins.");
                break;
            }
            if(check_draw(board)){
                score.draw++;
                print_board(board);
                printf("\nIt's a Draw!\n");
                break;
            }
            print_board(board);
            current_player = X;
        }


        if(game_mode == '1'  && current_player == O){   //Vs Computer
            computer_move(board);
            if(check_win(board,O)){
                score.computer++;
                print_board(board);
                printf("\nhaha, try again later\n");
                break;
            }
            if(check_draw(board)){
                score.draw++;
                print_board(board);
                printf("\nIt's a Draw!\n");
                break;
            }
            print_board(board);
            current_player = X;
        }
    }
}

void player_move(char board[BOARD_SIZE][BOARD_SIZE],char player)
{
    //If only one move is left (single box to play).. then directly making that move
    int i,j,count=0,x,y;
    for(i=0;i<BOARD_SIZE;i++){
        for(j=0;j<BOARD_SIZE;j++){
            if(board[i][j] == ' '){
                count++; //if 1 then only 1 last move possible
                x=i; //storing the indexes
                y=j;
            }
        }
    }

    if(game_mode == '1' && count == 1){
        board[x][y] = X;
        return;
    }


    if(game_mode == '2' && count == 1){
        board[x][y] = player;
        return;
    }



    char input[10]; //input buffer for player's move
    int row,col;
    while(1){
        printf("\nPlayer %c's Turn: \n",player);
        printf("Enter (Row Column)(1-3) separated by a space: ");

        if(!fgets(input,sizeof(input),stdin)){ //if NULL or EOF is encountered
            printf("Input error. Try again.\n");
            continue;
        }
        fix_fgets(input);

        int n;//Error Handling for inputs having characters etc...//n will store how many characters have been read so far so ultimately it should hold the index of the null char(due to fix_fgets)
        if(sscanf(input,"%d%d%n",&row,&col,&n) != 2  || input[n] != '\0'){
           printf("INVALID INPUT. Please enter two numbers (1-3) separated by a space.\n");
           continue;
        }

        if(row < 1 || row > 3 || col < 1 || col > 3 ){  //makes sure the input entered is in range of the array
            printf("Move not possible. Try again R(1-3) C(1-3)\n");
            continue;
        }
        row--;col--; //zero indexing for already occupied cases
        if(board[row][col] != ' '){ //checking for non-occupied places
            printf("Already occupied. Try again!\n");
            continue;

        }
        break; //CORRECT INPUT So exiting the loop
    }  //whenever invalid move is played .. the loop continues to ask for the move again
    board[row][col] = player;  //assigning X,O to it s index so that they can get printed
}

void computer_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    //1. Immediate win
    int i,j;
    for(i=0;i<BOARD_SIZE;i++){
        for(j=0;j<BOARD_SIZE;j++){
            if(board[i][j] == ' '){
                board[i][j] = O;
                if(check_win(board,O)){
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }

    //2.Counter Block
    for(i=0;i<BOARD_SIZE;i++){
        for(j=0;j<BOARD_SIZE;j++){
            if(board[i][j] == ' '){
                board[i][j] = X;
                if(check_win(board,X)){
                    board[i][j] = O;
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }


    if(difficulty == '2'){
        //3. Occupying Center
        if(board[1][1] == ' '){
            board[1][1] = O;
            return;
        }

        //4.Occupying first possible Corner
        int corner[4][2] = {{0,0},  //coordinates of corners
                            {0,2},
                            {2,0},
                            {2,2}};
        for(i=0;i<4;i++){
            if (board[corner[i][0]][corner[i][1]] == ' '){ //accessing single single values from corner array
                board[corner[i][0]][corner[i][1]] = O;
                return;
            }
        }
    }

    //5. Any first possible move(first possible edge move)
    for(i=0;i<BOARD_SIZE;i++){
        for(j=0;j<BOARD_SIZE;j++){
            if(board[i][j] == ' '){
                board[i][j] = O;
                return;
            }
        }
    }
}

int invalid_move(char board[BOARD_SIZE][BOARD_SIZE],int row,int col)
{
    if(row < 0 || row > 2 || col < 0 || col > 2 ){  //makes sure the input entered is in range of the array
        //printf("Move not possible. Try again R(1-3) C(1-3)\n");
        return 1;
    }
    if(board[row][col] != ' '){ //checking for non-occupied places
        printf("Already occupied. Try again!\n");
        return 1;
    }
    return 0;
}

int check_draw(char board[BOARD_SIZE][BOARD_SIZE])
{
    //will be called if check_win() returned 0(no win yet), so if there is no winner and all the 9 entries have been made , it will result in draw
    int i,j;
    for(i=0;i<BOARD_SIZE;i++){
        for(j=0;j<BOARD_SIZE;j++){
            if(board[i][j] == ' '){ //if any of the 9 places is still empty draw not possible
                return 0;
            }
        }
    }
    return 1; //DRAW
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE],char player)
{
    int i;
    for(i=0;i<BOARD_SIZE;i++){
        if(board[i][0] == player && board[i][1] == player && board[i][2] == player ){  //iterating through each row completely in order to check winner
            return 1; //WIN
        }
        if(board[0][i] == player && board[1][i] == player && board[2][i] == player ){  //iterating through each column completely in order to check winner
            return 1; //WIN
        }
        if((board[0][0] == player && board[1][1] == player && board[2][2] == player) || (board[2][0] == player && board[1][1] == player && board[0][2] == player)){ //checking each diagonal
            return 1; //WIN
        }
    }
    return 0;
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE])
{
    clear_screen();
    if(game_mode == 2){
        printf("Score - Player X: %d, Computer: %d, Draws: %d",score.player_1,score.computer,score.draw);
    }
    else{
        printf("Score - Player X: %d, Player O: %d, Draws: %d",score.player_1,score.player_2,score.draw);

    }

        printf("\nTic-Tac-Toe\n\n");

        int i,j;

        for(i=0;i<BOARD_SIZE;i++){ //rows

            if(i<BOARD_SIZE && i!=0){
                printf("---+---+---\n");
            }

            for(j=0;j<BOARD_SIZE;j++){  //columns

                if(j<BOARD_SIZE && j!=0){
                    printf("|");
            }

                printf(" %c ",board[i][j]);
            }
            printf("\n");
        }


}

void input_difficulty()
{
    while(1){
        printf("\n\nDifficulty Levels:");
        printf("\n1 - Human (Standard)");
        printf("\n2 - Impossible To Win");
        printf("\nEnter your Choice (1/2): ");

        difficulty = get_character();
        if(difficulty != '1' && difficulty != '2'){  //loop runs again if invalid input
            printf("\nInvalid Choice. Please try again!!!\n");
            printf("------------------------------------------\n\n");
        }
        else{
            break; //breaking from loop as correct choice entered
        }
    }
}

void input_game_mode()
{
    printf("Welcome To The Game OF Tic-Tac-Toe\n");
    printf("-------------------------------------\n");
    while(1){
        printf("\nGame-Modes:");
        printf("\n1. Vs COMPUTER");
        printf("\n2. Vs FRIEND");
        printf("\nSelect mode(1/2): ");
        game_mode=get_character();
        if(game_mode != '1' && game_mode != '2'){  //loop runs again if invalid input
                printf("\nInvalid Choice. Please try again!!!\n");
                printf("------------------------------------------\n");
            }
        else{
            break;
        }
    }
}

void clear_screen()
{
    #ifdef _WIN32  //for windows
        system("cls");
    #else   // for other OS like macos, linux, etc
        system("clear");
    #endif
}

char get_character()
{
    #ifdef _WIN32
        return getch(); //not typing return also working
    #else
        return getchar(); //not typing return also working
    #endif
}

void fix_fgets(char* string)
{
    string[strcspn(string,"\n")]='\0';
}

