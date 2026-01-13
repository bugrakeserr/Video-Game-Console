#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <ctype.h>

#define SIZE 3

char board[SIZE][SIZE];  // Tic Tac Toe board
int cursor_x = 0, cursor_y = 0;  // Cursor position
int turn = 1;  // 1 for Player X, -1 for Player O

// Function to initialize the board
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to display the board
void displayBoard() {
    system("clear");
    printf("Use WASD to move. Press Space to place mark.\n");
    if (turn == 1) printf("Player X's turn\n\n");
    else{
        printf("Player O's turn\n\n");
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == cursor_x && j == cursor_y) {
                printf("[%c]", board[i][j]);  // Highlight cursor position
            } else {
                printf(" %c ", board[i][j]);
            }
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int j = 0; j < SIZE; j++) {
                printf("---");
                if (j < SIZE - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
    usleep(90000);
}

// Function to check for a winner
char checkWinner() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
            return board[0][i];
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
        return board[0][2];

    // No winner yet
    return ' ';
}

// Function to check if the board is full (draw)
int isDraw() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ')
                return 0;  // Not full
        }
    }
    return 1;  // Full
}

void whoGoesFirst() {
    system("clear");
    printf("Welcome to Tic Tac Toe!\n");
    printf("Select who goes first: X or O by pressing the respective key on the keyboard. 'X' goes first by default.\n");
    printf("Press Q to quit.\n");
    char first_goes = tolower(getchar());
    if (first_goes== 'o') {
        turn = -1;
    }
    else if(first_goes == 'q'){
        raise(SIGTERM);
    }
    else if(first_goes != 'x'){
        printf("Invalid input. 'X' goes first by default.\n");
        sleep(1);
    }
}

void restartGame() {
    turn = 1;
    whoGoesFirst();
    initializeBoard();
    cursor_x = 0;
    cursor_y = 0;
}

// Main function
int main() {
    initializeBoard();
    char winner = ' ';
    char input;
    whoGoesFirst();

    while (1) {
        displayBoard();
        
        input = tolower(getchar());

        // Get player input

        // Move cursor based on WASD keys
        if (input == 'w' && cursor_x > 0) cursor_x--;
        else if (input == 's' && cursor_x < SIZE - 1) cursor_x++;
        else if (input == 'a' && cursor_y > 0) cursor_y--;
        else if (input == 'd' && cursor_y < SIZE - 1) cursor_y++;
        // Place mark when Enter (\n) is pressed
        else if (input == ' ' && board[cursor_x][cursor_y] == ' ') {
            if (turn == 1) {
                board[cursor_x][cursor_y] = 'X';
            } else {
                board[cursor_x][cursor_y] = 'O';
            }

            // Check for a winner
            winner = checkWinner();
            if (winner != ' ') {
                displayBoard();
                printf("Player %c wins!\n", winner);
                printf("Press Enter to restart the game.\n");
                printf("Press Q to quit.\n");
                while(1){
                    input = tolower(getchar());
                    if (input == 'q') {
                        raise(SIGTERM);
                    }
                    else if(input == '\n'){
                        restartGame();
                        break;
                    }
                }
                continue;
            }

            // Check for a draw
            if (isDraw()) {
                displayBoard();
                printf("It's a draw!\n");
                printf("Press Enter to restart the game.\n");
                printf("Press Q to quit.\n");
                input = tolower(getchar());
                if (input == 'q') {
                    raise(SIGTERM);
                }
                if(input == '\n'){
                    restartGame();
                }
                continue;
            }

            // Switch turn
            turn = -turn ;
        }
        else if (input == 'q') {
            raise(SIGTERM);
        }
    }

    return 0;
}
