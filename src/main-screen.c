#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <termios.h>
#include <signal.h>
#include <ctype.h>
#include <sys/wait.h>

struct termios original_termios;

// Global variables

char **games = NULL;
int count = 0;
char **start_exit = NULL;

pid_t child_pid = 0;

// reset_terminal function to reset the terminal settings 
void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
    if (games) {
        for (int i = 0; i < count; i++) {
            free(games[i]);
        }
        free(games);
        games = NULL;
    }
    if (start_exit) {
        free(start_exit);
        start_exit = NULL;
    }
    system("clear");
    exit(0);
}


// handle_sigint function to handle the SIGINT signal

void handle_sigint(int sig) {
    if (child_pid > 0) {
        kill(child_pid, SIGTERM);
    }
    else {
        reset_terminal();
    }
}


// enable_raw_mode function to enable raw mode
void enable_raw_mode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &original_termios);  // Save original terminal settings
    atexit(reset_terminal);  // Ensure reset on exit

    raw = original_termios;
    raw.c_lflag &= ~(ICANON | ECHO);  // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}


// is_executable function to check if a file is executable
int is_executable(const char* filename){
    struct stat file_stat;
    if(stat(filename, &file_stat) == 0){
        return S_ISREG(file_stat.st_mode) && (file_stat.st_mode & S_IXUSR);
    }
    return 0;
}


// add_game function to add a game to the list of games
void add_game(char ***games, int *count, const char *game_name){
    *games = realloc(*games, (*count + 1) * sizeof(char *));
    if (*games == NULL) {
        perror("Memory allocation failed");
        exit(1);
    }

    (*games)[*count] = malloc(strlen(game_name) + 1);
    if ((*games)[*count] == NULL) {
        perror("Memory allocation for game name failed");
        exit(1);
    }
    strcpy((*games)[*count], game_name);

    (*count)++;
}

// scan_folder function to scan the current directory for games
void scan_folder(const char* directory){
    struct dirent* entry;
    DIR *dp = opendir(directory);
    if (dp == NULL) {
        perror("Error opening directory");
        return;
    }

    while((entry = readdir(dp)) != NULL){
        if(strncmp(entry-> d_name, "game_", 5) == 0){
            char filepath[1024];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            if(is_executable(filepath)){
                add_game(&games, &count, filepath);
            }
        }
    }
    closedir(dp);
}

// display_screen function to display the main menu screen
void display_screen(int selectedColumn, int selectedRow){
    system("clear");
    printf("MAIN MENU\n\n");

    if (selectedRow == 0) {
        printf("[*] Start   ");
    } else {
        printf("[ ] Start   ");
    }
    char game_name[1024];
    strncpy(game_name, games[selectedColumn] + 2, strlen(games[selectedColumn]) - 2);
    game_name[strlen(games[selectedColumn]) - 2] = '\0';
    printf("%s        ", game_name);
    if (selectedRow == 1) {
        printf("[*] Exit\n");
    } else {
        printf("[ ] Exit\n");
    }
    printf("\n\nFor navigation use W and S to select the game.\n");
    printf("Use A and D to navigate between Start and Exit.\n");
    printf("Press Enter to select.\n");
    printf("Press Q to quit.\n");
}

// main function
int main(){
    signal(SIGINT, handle_sigint);
    enable_raw_mode();

    // Initialize variables
    int selectedColumn = 0;
    int selectedRow = 0;
    char input;

    // Scan the current directory for games
    scan_folder(".");
    start_exit = malloc(2 * sizeof(char *));
    if (start_exit == NULL) {
        perror("Memory allocation failed");
        exit(1);
    }
    start_exit[0] = (char *)"Start";
    start_exit[1] = (char *)"Exit";

    // Main loop
    while(1){
        // Display the main menu screen
        display_screen(selectedColumn, selectedRow);
        input = tolower(getchar());

        // Handle input
        if (input == 'w'){
            selectedColumn = (selectedColumn - 1 + count) % count;
        }
        else if (input == 's'){
            selectedColumn = (selectedColumn + 1) % count;
        }
        else if(input == 'd'){
            selectedRow = (selectedRow + 1) % 2;
        }
        else if(input == 'a'){
            selectedRow = (selectedRow - 1 + 2) % 2;
        }
        else if (input == '\n'){
            if (selectedRow == 0){
                child_pid = fork();
                if (child_pid == 0) {
                    // Child process
                    execlp(games[selectedColumn], games[selectedColumn], (char *)NULL);
                    // If execlp fails
                    perror("execlp failed");
                    exit(EXIT_FAILURE);
                } else if (child_pid < 0) {
                    // Fork failed
                    perror("fork failed");
                    exit(EXIT_FAILURE);
                }else{
                    wait(NULL);
                    child_pid = 0;
                }
                
            }
            else{
                raise(SIGINT);
            }
        }
        else if(input == 'q'){
            raise(SIGINT);
        }
    }
}