#include <stdio.h>
#include <ctype.h>
#include "battleship.h"

void initBoard() {
    for(int i = 1; i < 11; i ++)
        for(int j = 1; j < 11; j ++)
            board[i][j] = '~';
}

void printBoard() {
    for(int i = 0; i < 11; i ++) {
        for(int j = 0; j < 11; j ++)
            if(i == 0 && j == 0)
                printf("    ");
                else
                    if(i == 0)
                        printf("%d  ", j);
                    else
                        if(j == 0)
                            if(i < 10)
                                printf(" %d ", i);
                            else
                                printf("%d ", i);

                        else {
                            if(board[i][j] == '~')
                                printf("%s ~ %s", BLUE, RESET);
                            if(board[i][j] == 'V')
                                printf("%s V %s", GREEN, RESET);
                            if(board[i][j] == 'X')
                                printf("%s X %s", RED, RESET);
                        }
        printf("\n");
    }
}

void placeShip(SHIP S) {
    int height, width;

    if (S.rot == 'V') {
        height = S.size1;
        width = S.size2;  
    } else {
        height = S.size2;
        width = S.size1;
    }

    for (int i = S.r; i < S.r + height; i++) {
        for (int j = S.c; j < S.c + width; j++) {
            board[i][j] = 'V';
        }
    }

    addUnsafePlace(S);
}

int GetError(SHIP S) {
    if(S.r < 0 || S.r > 10 || S.c < 0 || S.c  > 10) {
        printf("Starting coordinates must be between 1-10\n");
        return 0;
    }

    if(S.rot != 'V' && S.rot != 'H') {
        printf("Invalid rotation\n");
        return 0;
    }
    if(S.rot == 'H') {
        if(S.c + S.size1 > 10) {
            printf("Out of bounds\n");
            return 0;
        }
    }
    else {
        if(S.r + S.size1 > 10) {
            printf("Out of bounds\n");
            return 0;
        }
    }
    return 1;
}

void getShip(SHIP *S) {
    int ok = 0;
    while(!ok) {
        printf("Enter %dx%d ship coordinates and rotation(V/H): ", S->size1, S->size2);
        if(scanf("%d %d %c", &S->r, &S->c, &S->rot) != 3) {
            printf("Not enough arguments\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF); 
            
            continue;
        }
        S->rot = toupper(S->rot);
        ok = GetError(*S);
    }
    placeShip(*S);
    printBoard(board);
}

void addUnsafePlace(SHIP S) {
    int height, width;

    if (S.rot == 'V') {
        height = S.size1;
        width = S.size2;  
    } else {
        height = S.size2;
        width = S.size1;
    }

    for(int i = S.r - 1; i <= S.r + height; i ++)
        for(int j = S.c - 1; j <= S.c + width; j ++)
            if(i >= 0 && i <= 10 && j >= 0 && j <= 10)
                if(board[i][j] == '~')
                    board[i][j] = 'X';
}