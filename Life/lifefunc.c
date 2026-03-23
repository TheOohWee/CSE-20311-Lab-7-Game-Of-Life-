#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "lifefunc.h"

void initBoard(char board[][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = ' ';
        }
    }
}

int inBounds(int r, int c) {
    return (r >= 0 && r < SIZE && c >= 0 && c < SIZE);
}

void addCell(char board[][SIZE], int r, int c) {
    if (inBounds(r, c)) {
        board[r][c] = 'X';
    }
}

void removeCell(char board[][SIZE], int r, int c) {
    if (inBounds(r, c)) {
        board[r][c] = ' ';
    }
}

void printBoard(char board[][SIZE]) {
    printf("+");
    for (int c = 0; c < SIZE; c++) {
        printf("-");
    }
    printf("+\n");

    for (int r = 0; r < SIZE; r++) {
        printf("|");
        for (int c = 0; c < SIZE; c++) {
            printf("%c", board[r][c]);
        }
        printf("|\n");
    }

    printf("+");
    for (int c = 0; c < SIZE; c++) {
        printf("-");
    }
    printf("+\n");
}

void interactiveMode(char board[][SIZE]) {
    char command;
    int r, c;

    while (1) {
        printBoard(board);
        printf("Enter command: ");
        scanf(" %c", &command);

        if (command == 'q') {
            break;
        }
        else if (command == 'a') {
            scanf("%d %d", &r, &c);
            addCell(board, r, c);
        }
        else if (command == 'r') {
            scanf("%d %d", &r, &c);
            removeCell(board, r, c);
        } // let's update the interactive mode with new commands
        else if (command == 'n') {
            moveToNextIteration(board);
        }
        else if (command == 'p') {
            playgame(board);
        }
    }
}

void batchMode(char board[][SIZE], char filename[]) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }

    char command;
    int r, c;

    while (fscanf(fp, " %c", &command) == 1) {
        if (command == 'p') {
            playgame(board);
        }
        else if (command == 'a') {
            fscanf(fp, "%d %d", &r, &c);
            addCell(board, r, c);
        }
    }

    fclose(fp);
    printBoard(board);
}

// count number of alive neighbor cells
int countn(char board[][SIZE], int r, int c) {
    int count = 0; 
    if (inBounds(r, c)) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                } else if (inBounds(r+i, c+j) && board[r+i][c+j] == 'X') {
                    count++;
                }
            }
        }
    }
    return count;
}

// moving to the new board
void moveToNextIteration(char board[][SIZE]) {
    char tempboard[SIZE][SIZE];
// writing the rules of the game, which is the funniest part
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            int n = countn(board, r, c);
            if (n == 3 && board[r][c] == ' ') {
                tempboard[r][c] = 'X';
            } else if ((board[r][c] == 'X') && (n == 2 || n == 3)) {
                tempboard[r][c] = 'X';
            } else {
                tempboard[r][c] = ' ';
            }
        }
    }

// we copy temporary board into board 
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = tempboard[r][c];
        }
    }
}

// continuous play function
void playgame(char board[][SIZE]) {
    while (1) {
        system("clear");
        printBoard(board);
        usleep(100000); // adjusted
        moveToNextIteration(board);
    }
}

