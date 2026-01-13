#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <ctype.h>

#define ROWS 15
#define COLS 15

// Global variables
int food_exist = 0;
int tail_x[ROWS * COLS]; // Array to store x-coordinates of the tail
int tail_y[ROWS * COLS]; // Array to store y-coordinates of the tail
int tail_length = 0;
char snake[ROWS][COLS];


// Function to handle signals

void handle_signal(int sig) {
    if (sig == SIGINT) {
        raise(SIGTERM);
    }
    else if(sig == SIGTERM){
        system("clear");
        exit(0);
    }
}

// Function to check if a key is pressed

int kbhit(void){
    int k;

    ioctl(STDIN_FILENO, FIONREAD, &k);

    return(k);
}


// Function to display the screen
void display_screen(char snake[ROWS][COLS]){
    system("clear");
    int i, j;
    for(i = 0; i < ROWS; i++){
        for(j = 0; j < COLS; j++){
            printf("%c", snake[i][j]);
        }
        printf("\n");
    }
    usleep(100000);
}

// Function to generate random food

void random_food(char snake[ROWS][COLS]){
    int rd_num = rand() % (ROWS * COLS);
    int rd_x = rd_num / COLS;
    int rd_y = rd_num % COLS;
    if(snake[rd_x][rd_y] == '.'){
        snake[rd_x][rd_y] = 'X';
        food_exist = 1;
    }
}


// Main function
int main(){

    // Enable raw mode
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);


    // Initialize the snake
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            snake[i][j] = '.';
        }
    }

    // Initialize the snake head

    int start_x = ROWS / 2;
    int start_y = COLS / 2;
    snake[start_x][start_y] = 'O';
    srand(time(NULL));
    char input = 'd';

    while (1) {

        // Check if food exists
        while (!food_exist) {
            random_food(snake);
        }
        
        // Display the screen
        display_screen(snake);
        if (kbhit()) {
            input = tolower(getchar());
        }

        // Calculate the new head position
        int new_x = start_x;
        int new_y = start_y;


        // Move the head based on the input
        if (input == 'w') new_x--;
        else if (input == 's') new_x++;
        else if (input == 'a') new_y--;
        else if (input == 'd') new_y++;
        else if (input == 'q') raise(SIGTERM);


        // Check for boundary collisions
        if (new_x < 0 || new_x >= ROWS || new_y < 0 || new_y >= COLS) {
            continue; // Skip move if hitting a boundary
        }


        // Check for self-collision
        
        if (snake[new_x][new_y] == '#') {
            continue; // Skip move if colliding with the tail
        }

        

        // Check if food is eaten
        if (snake[new_x][new_y] == 'X') {
            food_exist = 0;  // Food will be regenerated in the next loop
            tail_length++;   // Grow the tail
        }

        // Update the tail
        if (tail_length > 0) {
            // Save the last tail position to clear it
            int old_tail_x = tail_x[tail_length - 1];
            int old_tail_y = tail_y[tail_length - 1];

            // Shift tail positions forward
            for (int t = tail_length - 1; t > 0; t--) {
                tail_x[t] = tail_x[t - 1];
                tail_y[t] = tail_y[t - 1];
            }

            // Update the first tail segment to the current head position
            tail_x[0] = start_x;
            tail_y[0] = start_y;

            // Clear the old tail position if no growth happened
            snake[old_tail_x][old_tail_y] = '.';
        }

        // Update the head position
        snake[start_x][start_y] = '.';
        start_x = new_x;
        start_y = new_y;
        snake[start_x][start_y] = 'O';

        // Update the display of the tail
        for (int t = 0; t < tail_length; t++) {
            snake[tail_x[t]][tail_y[t]] = '#';
        }
    }
}