#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "lifefunc.h"

int main(int argc, char *argv[]) {
    char board[SIZE][SIZE];

    initBoard(board);

    if (argc == 1) {
        interactiveMode(board);
    }
    else if (argc == 2) {
        batchMode(board, argv[1]);
    }
    else {
        printf("Error: too many command line arguments\n");
        return 1;
    }

    return 0;
}

