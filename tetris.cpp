// Roll number: BSCS26022

#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;

void drawRectangle(Picture& img, int x, int y, int width, int height, int r, int g, int b) {
    int row = y;
    while (row < y + height) {
        int col = x;
        while (col < x + width) {
            if (row >= 0 && row < img.H && col >= 0 && col < img.W) {
                img.pic[row][col][0] = r;
                img.pic[row][col][1] = g;
                img.pic[row][col][2] = b;
            }
            col = col + 1;
        }
        row = row + 1;
    }
}

int board[20][10] = { 0 };

int pieces[7][4][4] = {
    // I piece
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },
    // O piece
    {
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // T piece
    {
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // S piece
    {
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // Z piece
    {
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // J piece
    {
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // L piece
    {
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    }
};

int currentPiece = 0;
int nextPiece = 1;
int pieceBag[7];
int bagIndex = 0;
int pieceX = 3;
int pieceY = 0;

int currentShape[4][4] = { 0 };

double lastFallTime = -1;
double fallDelay = 0.7;

bool pieceLocked = false;
bool gameOver = false;
bool paused = false;

int totalLines = 0;
int score = 0;
int level = 1;

void loadCurrentShape() {
    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            currentShape[row][col] = pieces[currentPiece][row][col];
            col = col + 1;
        }
        row = row + 1;
    }
}

int digits[10][7][5] = {
    {{0,1,1,1,0},{1,0,0,0,1},{1,0,0,1,1},{1,0,1,0,1},{1,1,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
    {{0,0,1,0,0},{0,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,1,1,1,0}},
    {{1,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1}},
    {{1,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1},{0,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,1}},
    {{1,0,0,1,0},{1,0,0,1,0},{1,0,0,1,0},{1,1,1,1,1},{0,0,0,1,0},{0,0,0,1,0},{0,0,0,1,0}},
    {{1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,1}},
    {{1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1}},
    {{1,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1},{0,0,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0}},
    {{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1}},
    {{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,1}}
};

// Letter order: L, E, V, S, C, O, R, I, N, X, T, B, K, G, A, M, P, U, D.
int labelLetters[19][7][5] = {
    // L
    {{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1}},
    // E
    {{1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1}},
    // V
    {{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,1,0,1,0},{0,0,1,0,0}},
    // S
    {{0,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{0,1,1,1,0},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,0}},
    // C
    {{0,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{0,1,1,1,1}},
    // O
    {{0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
    // R
    {{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,1,0,0},{1,0,0,1,0},{1,0,0,0,1}},
    // I
    {{1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{1,1,1,1,1}},
    // N
    {{1,0,0,0,1},{1,1,0,0,1},{1,0,1,0,1},{1,0,0,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1}},
    // X
    {{1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,1,0,1,0},{1,0,0,0,1}},
    // T
    {{1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0}},
    // B
    {{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0}},
    // K
    {{1,0,0,0,1},{1,0,0,1,0},{1,0,1,0,0},{1,1,0,0,0},{1,0,1,0,0},{1,0,0,1,0},{1,0,0,0,1}},
    // G
    {{0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,0},{1,0,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
    // A
    {{0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1}},
    // M
    {{1,0,0,0,1},{1,1,0,1,1},{1,0,1,0,1},{1,0,1,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1}},
    // P
    {{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0}},
    // U
    {{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0}},
    // D
    {{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0}}
};

void drawBoard(Picture& img) {
    int cellSize = 30;
    int startX = 30;
    int startY = 50;
    int row = 0;

    while (row < 20) {
        int col = 0;
        while (col < 10) {
            int x = startX + col * cellSize;
            int y = startY + row * cellSize;

            if (board[row][col] == 1) {
                drawRectangle(img, x, y, 29, 29, 58, 185, 232);
            }
            else {
                drawRectangle(img, x, y, 29, 29, 35, 40, 55);
            }
            col = col + 1;
        }
        row = row + 1;
    }
}

void drawDigit(Picture& img, int digit, int x, int y, int size) {
    int row = 0;
    while (row < 7) {
        int col = 0;
        while (col < 5) {
            if (digits[digit][row][col] == 1) {
                drawRectangle(img, x + col * size, y + row * size,
                    size, size, 255, 255, 255);
            }
            col = col + 1;
        }
        row = row + 1;
    }
}

void drawNumber(Picture& img, int number, int x, int y) {
    int temp = number;
    int digitArray[10];
    int count = 0;

    if (temp == 0) {
        digitArray[count] = 0;
        count = count + 1;
    }

    while (temp > 0 && count < 10) {
        digitArray[count] = temp % 10;
        temp = temp / 10;
        count = count + 1;
    }

    int i = count - 1;
    while (i >= 0) {
        drawDigit(img, digitArray[i], x, y, 3);
        x = x + 20;
        i = i - 1;
    }
}

int getLetterIndex(char letter) {
    if (letter == 'L') return 0;
    if (letter == 'E') return 1;
    if (letter == 'V') return 2;
    if (letter == 'S') return 3;
    if (letter == 'C') return 4;
    if (letter == 'O') return 5;
    if (letter == 'R') return 6;
    if (letter == 'I') return 7;
    if (letter == 'N') return 8;
    if (letter == 'X') return 9;
    if (letter == 'T') return 10;
    if (letter == 'B') return 11;
    if (letter == 'K') return 12;
    if (letter == 'G') return 13;
    if (letter == 'A') return 14;
    if (letter == 'M') return 15;
    if (letter == 'P') return 16;
    if (letter == 'U') return 17;
    if (letter == 'D') return 18;
    return -1;
}

void drawLabel(Picture& img, const char label[], int x, int y) {
    int i = 0;
    while (label[i] != '\0') {
        int letter = getLetterIndex(label[i]);

        if (letter != -1) {
            int row = 0;
            while (row < 7) {
                int col = 0;
                while (col < 5) {
                    if (labelLetters[letter][row][col] == 1) {
                        drawRectangle(img, x + col * 2, y + row * 2,
                            2, 2, 120, 210, 245);
                    }
                    col = col + 1;
                }
                row = row + 1;
            }
        }
        x = x + 13;
        i = i + 1;
    }
}

void drawGameTitle(Picture& img, const char label[], int x, int y, int size = 4) {
    int i = 0;
    while (label[i] != '\0') {
        int letter = getLetterIndex(label[i]);

        if (letter != -1) {
            int row = 0;
            while (row < 7) {
                int col = 0;
                while (col < 5) {
                    if (labelLetters[letter][row][col] == 1) {
                        drawRectangle(img, x + col * size, y + row * size,
                            size, size, 58, 185, 232);
                    }
                    col = col + 1;
                }
                row = row + 1;
            }
        }
        x = x + size * 6 + 1;
        i = i + 1;
    }
}

void drawNextPiece(Picture& img) {
    int cellSize = 18;
    int startX = 429;
    int startY = 520;

    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (pieces[nextPiece][row][col] == 1) {
                int x = startX + col * cellSize;
                int y = startY + row * cellSize;
                drawRectangle(img, x, y, cellSize - 1, cellSize - 1,
                    58, 185, 232);
            }
            col = col + 1;
        }
        row = row + 1;
    }
}

void drawSideBar(Picture& img) {
    drawRectangle(img, 360, 50, 210, 600, 27, 27, 47);
    drawRectangle(img, 380, 80, 170, 100, 35, 40, 55);
    drawRectangle(img, 380, 210, 170, 100, 35, 40, 55);
    drawRectangle(img, 380, 340, 170, 100, 35, 40, 55);
    drawRectangle(img, 380, 470, 170, 150, 35, 40, 55);

    drawLabel(img, "LEVEL", 400, 95);
    drawNumber(img, level, 400, 125);

    drawLabel(img, "SCORE", 400, 225);
    drawNumber(img, score, 400, 255);

    drawLabel(img, "LINES", 400, 355);
    drawNumber(img, totalLines, 400, 385);

    drawLabel(img, "NEXT BLOCK", 400, 485);
    drawNextPiece(img);
}

void drawGameOver(Picture& img) {
    drawRectangle(img, 55, 250, 280, 145, 27, 27, 47);
    drawRectangle(img, 60, 255, 270, 135, 35, 40, 55);

    drawGameTitle(img, "GAME OVER", 78, 270);
    drawLabel(img, "SCORE", 140, 315);
    drawNumber(img, score, 145, 340);
    drawLabel(img, "PRESS R TO RESTART", 78, 370);
}

void drawPauseScreen(Picture& img) {
    drawRectangle(img, 55, 250, 280, 100, 27, 27, 47);
    drawRectangle(img, 60, 255, 270, 90, 35, 40, 55);

    drawGameTitle(img, "PAUSED", 105, 285);
}

void drawPiece(Picture& img) {
    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (currentShape[row][col] == 1) {
                int x = 30 + (pieceX + col) * 30;
                int y = 50 + (pieceY + row) * 30;
                drawRectangle(img, x, y, 30, 30, 58, 185, 232);
            }
            col = col + 1;
        }
        row = row + 1;
    }
}

void rotatePiece() {
    if (currentPiece == 1) {
        return;
    }

    int rotated[4][4] = { 0 };
    int row = 0;

    while (row < 4) {
        int col = 0;
        while (col < 4) {
            rotated[col][3 - row] = currentShape[row][col];
            col = col + 1;
        }
        row = row + 1;
    }

    row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (rotated[row][col] == 1) {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow < 0 || boardRow >= 20 ||
                    boardCol < 0 || boardCol >= 10) {
                    return;
                }

                if (board[boardRow][boardCol] == 1) {
                    return;
                }
            }
            col = col + 1;
        }
        row = row + 1;
    }

    row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            currentShape[row][col] = rotated[row][col];
            col = col + 1;
        }
        row = row + 1;
    }
}

bool canMoveDown() {
    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (currentShape[row][col] == 1) {
                int nextRow = pieceY + row + 1;
                int nextCol = pieceX + col;

                if (nextRow >= 20) {
                    return false;
                }
                if (nextCol < 0 || nextCol >= 10) {
                    return false;
                }
                if (board[nextRow][nextCol] == 1) {
                    return false;
                }
            }
            col = col + 1;
        }
        row = row + 1;
    }
    return true;
}

bool canMoveTo(int newX, int newY) {
    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (currentShape[row][col] == 1) {
                int boardRow = newY + row;
                int boardCol = newX + col;

                if (boardRow < 0 || boardRow >= 20 ||
                    boardCol < 0 || boardCol >= 10) {
                    return false;
                }
                if (board[boardRow][boardCol] == 1) {
                    return false;
                }
            }
            col = col + 1;
        }
        row = row + 1;
    }
    return true;
}

bool canPlacePiece() {
    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (currentShape[row][col] == 1) {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow < 0 || boardRow >= 20 ||
                    boardCol < 0 || boardCol >= 10) {
                    return false;
                }
                if (board[boardRow][boardCol] == 1) {
                    return false;
                }
            }
            col = col + 1;
        }
        row = row + 1;
    }
    return true;
}

void shuffleBag() {
    int i = 0;
    while (i < 7) {
        pieceBag[i] = i;
        i = i + 1;
    }

    i = 6;
    while (i > 0) {
        int j = rand() % (i + 1);
        int temp = pieceBag[i];
        pieceBag[i] = pieceBag[j];
        pieceBag[j] = temp;
        i = i - 1;
    }
    bagIndex = 0;
}

int getNextPiece() {
    if (bagIndex >= 7) {
        shuffleBag();
    }

    int selectedPiece = pieceBag[bagIndex];
    bagIndex = bagIndex + 1;
    return selectedPiece;
}

void spawnNextPiece() {
    currentPiece = nextPiece;
    loadCurrentShape();
    nextPiece = getNextPiece();

    pieceX = 3;
    pieceY = 0;

    pieceLocked = false;
    lastFallTime = get_time();

    if (canPlacePiece() == false) {
        pieceLocked = true;
        gameOver = true;
        cout << "Game Over" << endl;
    }
}

int clearLines() {
    int cleared = 0;
    int row = 19;

    while (row >= 0) {
        int col = 0;
        bool full = true;

        while (col < 10) {
            if (board[row][col] == 0) {
                full = false;
            }
            col = col + 1;
        }

        if (full == true) {
            cleared = cleared + 1;
            int moveRow = row;

            while (moveRow > 0) {
                col = 0;
                while (col < 10) {
                    board[moveRow][col] = board[moveRow - 1][col];
                    col = col + 1;
                }
                moveRow = moveRow - 1;
            }

            col = 0;
            while (col < 10) {
                board[0][col] = 0;
                col = col + 1;
            }
        }
        else {
            row = row - 1;
        }
    }
    return cleared;
}

void calculateScore(int linesCleared) {
    if (linesCleared == 1) {
        score = score + 100;
    }
    else if (linesCleared == 2) {
        score = score + 300;
    }
    else if (linesCleared == 3) {
        score = score + 500;
    }
    else if (linesCleared == 4) {
        score = score + 800;
    }
}

void updateLevel() {
    level = totalLines / 10 + 1;
    fallDelay = 0.7 - (level - 1) * 0.1;

    if (fallDelay < 0.2) {
        fallDelay = 0.2;
    }
}

bool isTopRowOccupied() {
    int col = 0;
    while (col < 10) {
        if (board[0][col] == 1) {
            return true;
        }
        col = col + 1;
    }
    return false;
}

void lockPiece() {
    if (pieceLocked == true) {
        return;
    }

    int row = 0;
    while (row < 4) {
        int col = 0;
        while (col < 4) {
            if (currentShape[row][col] == 1) {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow >= 0 && boardRow < 20 &&
                    boardCol >= 0 && boardCol < 10) {
                    board[boardRow][boardCol] = 1;
                }
            }
            col = col + 1;
        }
        row = row + 1;
    }

    pieceLocked = true;
    int linesCleared = clearLines();

    totalLines = totalLines + linesCleared;
    calculateScore(linesCleared);
    updateLevel();
    spawnNextPiece();
}

void automaticFall() {
    if (pieceLocked == true) {
        return;
    }

    double currentTime = get_time();

    if (lastFallTime == -1) {
        lastFallTime = currentTime;
    }

    if (currentTime - lastFallTime >= fallDelay) {
        if (canMoveDown()) {
            pieceY = pieceY + 1;
        }
        else {
            lockPiece();
        }
        lastFallTime = currentTime;
    }
}

void movePiece() {
    if (pieceLocked == true || gameOver == true) {
        return;
    }

    // Hard drop: move the piece down as far as possible.
    if (is_key_pressed(32)) {
        while (canMoveDown()) {
            pieceY = pieceY + 1;
        }
        lockPiece();
        return;
    }

    if (is_key_pressed(263)) {
        if (canMoveTo(pieceX - 1, pieceY)) {
            pieceX = pieceX - 1;
        }
    }

    if (is_key_pressed(262)) {
        if (canMoveTo(pieceX + 1, pieceY)) {
            pieceX = pieceX + 1;
        }
    }

    if (is_key_pressed(264)) {
        if (canMoveTo(pieceX, pieceY + 1)) {
            pieceY = pieceY + 1;
        }
        else {
            lockPiece();
        }
    }

    if (is_key_pressed(265)) {
        rotatePiece();
    }
}

void restartGame() {
    int row = 0;
    while (row < 20) {
        int col = 0;
        while (col < 10) {
            board[row][col] = 0;
            col = col + 1;
        }
        row = row + 1;
    }

    score = 0;
    totalLines = 0;
    level = 1;
    fallDelay = 0.7;

    shuffleBag();
    currentPiece = getNextPiece();
    nextPiece = getNextPiece();

    pieceX = 3;
    pieceY = 0;

    loadCurrentShape();

    pieceLocked = false;
    gameOver = false;
    paused = false;
    lastFallTime = get_time();
}

int main() {
    srand(time(0));
    shuffleBag();

    currentPiece = getNextPiece();
    nextPiece = getNextPiece();

    img.W = 600;
    img.H = 660;

    loadCurrentShape();

    cout << "Q: quit\n";

    while (true) {

        // Press R after Game Over to start a new game.
        if (gameOver == true && is_key_pressed('R')) {
            restartGame();
        }

        // Press P to pause or resume the game.
        if (gameOver == false && is_key_pressed('P')) {
            paused = !paused;
            lastFallTime = get_time();
        }

        // Only move and drop pieces when the game is not paused.
        if (paused == false && gameOver == false) {
            movePiece();
            automaticFall();
        }

        drawRectangle(img, 0, 0, img.W, img.H, 18, 24, 38);

        // Larger title above the board and sidebar.
        drawGameTitle(img, "TETRIS", 207, 7, 5);

        drawBoard(img);

        if (gameOver == false) {
            drawPiece(img);
        }

        drawSideBar(img);

        // Show the pause screen.
        if (paused == true && gameOver == false) {
            drawPauseScreen(img);
        }

        // Show the Game Over panel when the game ends.
        if (gameOver == true) {
            drawGameOver(img);
        }

        if (display(img, 60) == false) {
            break;
        }

        if (is_key_pressed('Q')) {
            close_display();
            break;
        }
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm

./tetris_app.exe

cd ~/Downloads/CS26B-tetris

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/