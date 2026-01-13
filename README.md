# CMPE322 Operating Systems - Homework

## Project Overview

This project implements a virtual disk management system and a collection of terminal-based games in C. The system creates and manages a virtual disk image with mounting/unmounting capabilities, and includes three classic games: Paddle, Snake, and Tic-Tac-Toe.

## Project Structure

```
.
├── initialize.sh          # Creates the virtual disk image (100MB)
├── startup.sh             # Mounts the virtual disk and creates symbolic link
├── terminate.sh           # Unmounts the disk and detaches loop device
├── purge.sh              # Removes the disk image completely
└── src/
    ├── main-screen.c     # Main menu launcher for games
    ├── paddle.c          # Pong-like paddle game
    ├── snake.c           # Classic snake game
    └── tictactoe.c       # Two-player tic-tac-toe game
```

## Features

### Virtual Disk Management

#### 1. **initialize.sh**
- Creates a 100MB virtual disk image (`storage_vgc.img`)
- Uses `dd` command to allocate disk space
- Overwrites any existing image file

#### 2. **startup.sh**
- Attaches the disk image to a loop device
- Formats the disk with ext4 filesystem (if not already formatted)
- Mounts the disk at `./mount` directory
- Creates a symbolic link `virtual_disk` pointing to the loop device

#### 3. **terminate.sh**
- Unmounts the virtual disk
- Detaches the loop device
- Removes the symbolic link
- Cleans up the mount directory

#### 4. **purge.sh**
- Calls `terminate.sh` to clean up mounted resources
- Deletes the disk image file completely

### Games

#### 1. **Main Screen (main-screen.c)**
- Interactive menu system for launching games
- Displays available games in the current directory (prefixed with `game_`)
- Navigation:
  - **W/S**: Select game
  - **A/D**: Navigate between Start/Exit options
  - **Enter**: Confirm selection
  - **Q**: Quit application
- Features:
  - Enables raw terminal mode for instant key response
  - Handles SIGINT signal for clean exit
  - Forks child processes to run selected games
  - Dynamically scans for executable game files

#### 2. **Paddle Game (paddle.c)**
- Classic Pong-like single-player game
- Dimensions: 30x15 game field
- Features:
  - Ball bounces off walls and paddle
  - Paddle size: 3 units
  - Real-time ball movement with collision detection
- Controls:
  - **W**: Move paddle up
  - **S**: Move paddle down
  - **Q**: Quit game
- Game over when ball passes the paddle
- Option to restart or quit after game over

#### 3. **Snake Game (snake.c)**
- Classic snake game implementation
- Grid size: 15x15
- Features:
  - Snake grows when eating food
  - Random food generation
  - Self-collision detection
  - Boundary collision prevention
  - Tail tracking system
- Controls:
  - **W**: Move up
  - **S**: Move down
  - **A**: Move left
  - **D**: Move right
  - **Q**: Quit game
- Display symbols:
  - `O`: Snake head
  - `#`: Snake body
  - `X`: Food
  - `.`: Empty space

#### 4. **Tic-Tac-Toe (tictactoe.c)**
- Two-player turn-based game
- 3x3 game board
- Features:
  - Player selection (X or O goes first)
  - Win detection (rows, columns, diagonals)
  - Draw detection
  - Cursor-based position selection
  - Restart functionality after game ends
- Controls:
  - **W/S**: Move cursor vertically
  - **A/D**: Move cursor horizontally
  - **Space**: Place mark (X or O)
  - **Q**: Quit game
- Game restart option after win/draw

## Technical Details

### Common Features Across Games

1. **Raw Terminal Mode**
   - Disables canonical mode and echo for immediate key input
   - Restores terminal settings on exit

2. **Signal Handling**
   - Proper handling of SIGINT (Ctrl+C) and SIGTERM
   - Clean resource cleanup on termination

3. **Non-blocking Input**
   - Uses `kbhit()` function with `ioctl()` to check for available input
   - Allows continuous gameplay without blocking

4. **Screen Management**
   - Uses `system("clear")` for screen updates
   - Real-time display refresh with controlled delays (`usleep()`)

### Virtual Disk Technical Details

- **Image Size**: 100MB
- **Filesystem**: ext4
- **Loop Device**: Automatic allocation with `losetup`
- **Mount Point**: `./mount/`
- **Symbolic Link**: `virtual_disk` → loop device

## Requirements

- Linux/Unix operating system (macOS compatible)
- GCC compiler for C programs
- Root/sudo privileges for disk operations
- Terminal with ANSI support

## Installation & Usage

### Setting Up the Virtual Disk

```bash
# 1. Create the virtual disk image
./initialize.sh

# 2. Mount the disk
./startup.sh

# 3. Use the disk (it will be mounted at ./mount)
# Files can be stored in the mount directory

# 4. When finished, unmount the disk
./terminate.sh

# 5. (Optional) Delete the disk image completely
./purge.sh
```

### Compiling the Games

```bash
# Navigate to the src directory
cd src

# Compile main screen
gcc -o ../game_menu main-screen.c

# Compile paddle game
gcc -o ../game_paddle paddle.c

# Compile snake game
gcc -o ../game_snake snake.c

# Compile tic-tac-toe game
gcc -o ../game_tictactoe tictactoe.c

# Make all games executable
chmod +x ../game_*
```

### Running the Games

```bash
# Run the main menu (it will automatically detect games)
./game_menu

# Or run games directly
./game_paddle
./game_snake
./game_tictactoe
```

## Implementation Notes

### Memory Management
- Dynamic memory allocation for game list in main-screen.c
- Proper cleanup with `atexit()` function
- No memory leaks in normal operation

### Process Management
- Uses `fork()` and `execlp()` to launch games as child processes
- Parent process waits for child completion with `wait()`
- Proper signal handling between parent and child processes

### File Permissions
- All shell scripts require execute permissions
- Games must be prefixed with `game_` to appear in menu
- Scripts use sudo for privileged operations

## Known Limitations

1. Games require terminal window to support ANSI escape sequences
2. Virtual disk operations require sudo privileges
3. Paddle game ball speed is fixed
4. Snake game has no score tracking
5. No multiplayer networking support

## Testing

The project has been tested on:
- macOS (as indicated by the workspace path)
- Standard terminal environments

### Test Scenarios
1. ✓ Virtual disk creation and mounting
2. ✓ Virtual disk unmounting and cleanup
3. ✓ Game menu navigation
4. ✓ Game launching and termination
5. ✓ Signal handling (Ctrl+C)
6. ✓ Clean resource cleanup

## Future Improvements

- Add score tracking to games
- Implement difficulty levels
- Add sound effects (if terminal supports beep)
- Create a high score system
- Add more games
- Improve game graphics with better ASCII art
- Add color support using ncurses library

## License

This project is submitted as coursework for CMPE322 Operating Systems course.

**Note**: This project demonstrates understanding of:
- Shell scripting
- System programming in C
- Process management
- Signal handling
- Terminal I/O manipulation
- File system operations
- Loop devices and mounting