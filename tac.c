#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void displayMenu(void);
void displayInstructions(void);
void playGame(int *scoreX, int *scoreO, int *draws, int vsComputer);
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int makeMove(char board[SIZE][SIZE], int choice, char mark);
int getComputerMove(char board[SIZE][SIZE]);
char checkWinner(char board[SIZE][SIZE]);
void clearInputBuffer(void);

int main(void) {
    int choice;
    int scoreX = 0, scoreO = 0, draws = 0;

    srand((unsigned int)time(NULL));

    while (1) {
        displayMenu();
        printf("Session Score -> Player X: %d | Player O/CPU: %d | Draws: %d\n", scoreX, scoreO, draws);
        printf("------------------------------------\n");
        printf("Enter your choice (1-4): ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid input. Please enter a number (1-4).\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                playGame(&scoreX, &scoreO, &draws, 0);
                break;
            case 2:
                playGame(&scoreX, &scoreO, &draws, 1);
                break;
            case 3:
                displayInstructions();
                break;
            case 4:
                printf("\nFinal Score -> Player X: %d | Player O/CPU: %d | Draws: %d\n", scoreX, scoreO, draws);
                printf("Thanks for playing! Goodbye.\n");
                return 0;
            default:
                printf("\n[Error] Please select a valid option (1-4).\n");
        }
    }
    return 0;
}

void displayMenu(void) {
    printf("\n====================================\n");
    printf("            TIC-TAC-TOE             \n");
    printf("====================================\n");
    printf("1. Player vs. Player (2P)\n");
    printf("2. Player vs. Computer (1P)\n");
    printf("3. How to Play\n");
    printf("4. Exit\n");
    printf("------------------------------------\n");
}

void displayInstructions(void) {
    printf("\n--- HOW TO PLAY ---\n");
    printf("1. Player 1 is 'X' and Player 2 (or Computer) is 'O'.\n");
    printf("2. The board cells are numbered 1 to 9.\n");
    printf("3. Enter the number of an empty cell to place your mark.\n");
    printf("4. Align 3 marks horizontally, vertically, or diagonally to win.\n");
    printf("5. If all 9 cells are filled with no winner, the game ends in a draw.\n\n");
}

void playGame(int *scoreX, int *scoreO, int *draws, int vsComputer) {
    char board[SIZE][SIZE];
    int currentPlayer = 1;
    int moves = 0;
    int cellChoice;
    char winner = ' ';

    initializeBoard(board);

    while (moves < SIZE * SIZE && winner == ' ') {
        displayBoard(board);
        char currentMark = (currentPlayer == 1) ? 'X' : 'O';

        if (currentPlayer == 2 && vsComputer) {
            cellChoice = getComputerMove(board);
            printf("Computer (O) chooses cell %d.\n", cellChoice);
            makeMove(board, cellChoice, currentMark);
        } else {
            printf("Player %d (%c), enter a cell number (1-9): ", currentPlayer, currentMark);
            if (scanf("%d", &cellChoice) != 1) {
                printf("[Error] Invalid input! Please enter a number from 1 to 9.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();

            if (!makeMove(board, cellChoice, currentMark)) {
                printf("[Warning] Invalid move! Cell %d is out of range or already occupied.\n", cellChoice);
                continue;
            }
        }

        moves++;
        winner = checkWinner(board);

        if (winner == ' ') {
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }

    displayBoard(board);

    if (winner == 'X') {
        printf("====================================\n");
        printf("   PLAYER 1 (X) WINS THIS MATCH!    \n");
        printf("====================================\n");
        (*scoreX)++;
    } else if (winner == 'O') {
        printf("====================================\n");
        if (vsComputer) {
            printf("    COMPUTER (O) WINS THIS MATCH!   \n");
        } else {
            printf("   PLAYER 2 (O) WINS THIS MATCH!    \n");
        }
        printf("====================================\n");
        (*scoreO)++;
    } else {
        printf("====================================\n");
        printf("            IT'S A DRAW!            \n");
        printf("====================================\n");
        (*draws)++;
    }
}

int getComputerMove(char board[SIZE][SIZE]) {
    for (int cell = 1; cell <= 9; cell++) {
        int r = (cell - 1) / SIZE;
        int c = (cell - 1) % SIZE;
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            char backup = board[r][c];
            board[r][c] = 'O';
            if (checkWinner(board) == 'O') {
                board[r][c] = backup;
                return cell;
            }
            board[r][c] = backup;
        }
    }

    for (int cell = 1; cell <= 9; cell++) {
        int r = (cell - 1) / SIZE;
        int c = (cell - 1) % SIZE;
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            char backup = board[r][c];
            board[r][c] = 'X';
            if (checkWinner(board) == 'X') {
                board[r][c] = backup;
                return cell;
            }
            board[r][c] = backup;
        }
    }

    if (board[1][1] != 'X' && board[1][1] != 'O') {
        return 5;
    }

    int available[9];
    int count = 0;
    for (int cell = 1; cell <= 9; cell++) {
        int r = (cell - 1) / SIZE;
        int c = (cell - 1) % SIZE;
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            available[count++] = cell;
        }
    }

    return available[rand() % count];
}

void initializeBoard(char board[SIZE][SIZE]) {
    char cell = '1';
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = cell++;
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("     |     |     \n");
        printf("  %c  |  %c  |  %c  \n", board[i][0], board[i][1], board[i][2]);
        if (i < SIZE - 1) {
            printf("_____|_____|_____\n");
        } else {
            printf("     |     |     \n");
        }
    }
    printf("\n");
}

int makeMove(char board[SIZE][SIZE], int choice, char mark) {
    if (choice < 1 || choice > 9) {
        return 0;
    }
    int row = (choice - 1) / SIZE;
    int col = (choice - 1) % SIZE;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return 0;
    }

    board[row][col] = mark;
    return 1;
}

char checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return ' ';
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}