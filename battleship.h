#define BLUE  "\033[0;34m"
#define RED   "\033[0;31m"
#define GREEN "\033[0;32m"
#define RESET "\033[0m"

typedef struct {
    int r;
    int c;
    int size1;
    int size2;
    char rot;
} SHIP;

extern char board[11][11];

void initBoard();
void printBoard();
void placeShip(SHIP S);

int GetError(SHIP S);
void getShip(SHIP *S);
void addUnsafePlace(SHIP S);
/**
int fireShot();
void isGameOver();
*/