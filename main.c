#include <stdio.h>
#include "battleship.h"

char board[11][11];

int main() {
    SHIP S[4];
    initBoard(board);
    printBoard(board);

    for(int i = 0; i < 4; i ++) {
        S[i].size1 = (i % 2 == 0 ? 3 : 4);
        S[i].size2 = (i < 2 ? 1 : 2);
        getShip(&S[i]);
    }
}