#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <ctype.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_SIZE 3

// Ball position and direction
int ball_x, ball_y, ball_dx = 1, ball_dy = 1;

// Paddle position
int paddle_y;


int kbhit(void){
    int k;

    ioctl(STDIN_FILENO, FIONREAD, &k);

    return(k);
}

// Function to display the game screen
void display_screen() {
    system("clear");

    // Draw top border
    for (int x = 0; x < WIDTH + 2; x++) {
        printf("-");
    }
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 && y >= paddle_y && y < paddle_y + PADDLE_SIZE) {
                // Draw paddle
                printf("|");
            } else if (x == ball_x && y == ball_y) {
                // Draw ball
                printf("O");
            } else {
                // Empty space
                printf(" ");
            }
        }

        printf("|"); // Right border
        printf("\n");
    }

    // Draw bottom border
    for (int x = 0; x < WIDTH + 2; x++) {
        printf("-");
    }
    printf("\n");
}

void initialize_game(){
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    paddle_y = HEIGHT / 2 - PADDLE_SIZE / 2;
    
}

// Function to move the ball and handle collisions
void move_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Handle vertical wall collisions
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Handle paddle collision
    if (ball_x == 1 && ball_y >= paddle_y && ball_y < paddle_y + PADDLE_SIZE) {
        ball_dx *= -1;
    }

    // Handle game over (ball misses the paddle)
    if (ball_x < -1) {
        printf("Game Over! You missed the ball.\n");
        printf("Press Enter to restart or 'q' to quit.\n");
        char choice;
        while(1){
            choice = tolower(getchar());
            if(choice == '\n'){
                initialize_game();
                break;
            }
            else if(choice == 'q'){
                exit(0);
            }
        }
    }

    // Handle right wall collision
    if (ball_x >= WIDTH - 1) {
        ball_dx *= -1;
    }
}

int main() {

    initialize_game();
    system("clear");
    printf("Welcome to Pong-like Paddle Game!\n");
    printf("Use 'w' to move the paddle up and 's' to move it down.\n");
    printf("Press 'q' to quit.\n");
    sleep(2);

    while (1) {
        // Handle input
        if (kbhit()) {
            char c = tolower(getchar());
            if (c == 'w' && paddle_y > 0) {
                paddle_y--;
            } else if (c == 's' && paddle_y < HEIGHT - PADDLE_SIZE) {
                paddle_y++;
            } else if (c == 'q') {
                printf("Thanks for playing!\n");
                break;
            }
        }

        // Update game state
        move_ball();

        // Render the game
        display_screen();

        // Control game speed
        usleep(100000);
    }

    return 0;
}
