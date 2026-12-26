#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
void saveHighScore();
int board[ROWS][COLS] = {0};
bool gameOver = false;
bool paused = false;
int pieceX = 4;
int pieceY = 0;
int frameCounter = 0;
int score = 0;
int level = 1;
int highScore = 0;
int currentShape[4][4] = {
    {1, 1, 0, 0},
    {1, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
};
int nextShape[4][4] = {0};
int shapes[7][4][4] =
{
    // O-piece
    {
        {1, 1, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },

    // I-piece
    {
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },

    // T-piece
    {
        {0, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },

    // L-piece
    {
        {1, 0, 0, 0},
        {1, 0, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0}
    },

    // J-piece
    {
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0}
    },

    // S-piece
    {
        {0, 1, 1, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },

    // Z-piece
    {
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }
};

void drawBoard()
{
    int cellSize = 30;

    int row = 0;
    while (row < ROWS)
    {
        int col = 0;

        while (col < COLS)
        {
            int x = col * cellSize;
            int y = row * cellSize;

            int i = 0;
            while (i < cellSize)
            {
                // Top border
                img.pic[y][x + i][0] = 255;
                img.pic[y][x + i][1] = 255;
                img.pic[y][x + i][2] = 255;

                // Bottom border
                img.pic[y + cellSize - 1][x + i][0] = 255;
                img.pic[y + cellSize - 1][x + i][1] = 255;
                img.pic[y + cellSize - 1][x + i][2] = 255;

                // Left border
                img.pic[y + i][x][0] = 255;
                img.pic[y + i][x][1] = 255;
                img.pic[y + i][x][2] = 255;

                // Right border
                img.pic[y + i][x + cellSize - 1][0] = 255;
                img.pic[y + i][x + cellSize - 1][1] = 255;
                img.pic[y + i][x + cellSize - 1][2] = 255;

                i++;
            }

            col++;
        }
        row++;
    }
}

void drawPiece()
{
    int cellSize = 30;

    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentShape[row][col] == 1)
            {
                int y = (pieceY + row) * cellSize;
                int x = (pieceX + col) * cellSize;

                int i = 1;

                while (i < cellSize - 1)
                {
                    int j = 1;

                    while (j < cellSize - 1)
                    {
                        img.pic[y + i][x + j][0] = 255;
                        img.pic[y + i][x + j][1] = 255;
                        img.pic[y + i][x + j][2] = 0;

                        j++;
                    }

                    i++;
                }
            }

            col++;
        }

        row++;
    }
}
void drawNextPiece()
{
    int cellSize = 15;
    int startX = 200;
    int startY = 100;

    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (nextShape[row][col] == 1)
            {
                int y = startY + row * cellSize;
                int x = startX + col * cellSize;

                int i = 1;

                while (i < cellSize - 1)
                {
                    int j = 1;

                    while (j < cellSize - 1)
                    {
                        img.pic[y + i][x + j][0] = 255;
                        img.pic[y + i][x + j][1] = 255;
                        img.pic[y + i][x + j][2] = 0;

                        j++;
                    }

                    i++;
                }
            }

            col++;
        }

        row++;
    }
}

void clearPicture()
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0] = 0;
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;

            x++;
        }

        y++;
    }
}

void lockPiece()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentShape[row][col] == 1)
            {
                board[pieceY + row][pieceX + col] = 1;
            }

            col++;
        }

        row++;
    }
}

void drawLockedBlocks()
{
    int cellSize = 30;

    int row = 0;

    while (row < ROWS)
    {
        int col = 0;

        while (col < COLS)
        {
            if (board[row][col] == 1)
            {
                int y = row * cellSize;
                int x = col * cellSize;

                int i = 1;
                while (i < cellSize - 1)
                {
                    int j = 1;

                    while (j < cellSize - 1)
                    {
                        img.pic[y + i][x + j][0] = 255;
                        img.pic[y + i][x + j][1] = 255;
                        img.pic[y + i][x + j][2] = 0;

                        j++;
                    }

                    i++;
                }
            }

            col++;
        }

        row++;
    }
}

bool canMoveDown()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentShape[row][col] == 1)
            {
                int nextRow = pieceY + row + 1;
                int boardCol = pieceX + col;

                if (nextRow >= ROWS)
                {
                    return false;
                }

                if (row == 3 || currentShape[row + 1][col] == 0)
                {
                    if (board[nextRow][boardCol] == 1)
                    {
                        return false;
                    }
                }
            }

            col++;
        }

        row++;
    }

    return true;
}

bool canMoveLeft()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentShape[row][col] == 1)
            {
                int nextCol = pieceX + col - 1;
                int boardRow = pieceY + row;

                if (nextCol < 0)
                {
                    return false;
                }

                if (col == 0 || currentShape[row][col - 1] == 0)
                {
                    if (board[boardRow][nextCol] == 1)
                    {
                        return false;
                    }
                }
            }

            col++;
        }

        row++;
    }

    return true;
}

bool canMoveRight()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentShape[row][col] == 1)
            {
                int nextCol = pieceX + col + 1;
                int boardRow = pieceY + row;

                if (nextCol >= COLS)
                {
                    return false;
                }

                if (col == 3 || currentShape[row][col + 1] == 0)
                {
                    if (board[boardRow][nextCol] == 1)
                    {
                        return false;
                    }
                }
            }

            col++;
        }

        row++;
    }

    return true;
}

void clearRows()
{
    int row = ROWS - 1;

    while (row >= 0)
    {
        bool full = true;
        int col = 0;

        while (col < COLS)
        {
            if (board[row][col] == 0)
            {
                full = false;
            }

            col++;
        }

        if (full)
        {
           score += 100;
           if (score > highScore)
{
    highScore = score;
      saveHighScore();
}
level = (score / 500) + 1;

            int r = row;

            while (r > 0)
            {
                int c = 0;

                while (c < COLS)
                {
                    board[r][c] = board[r - 1][c];
                    c++;
                }

                r--;
            }

            int c = 0;

            while (c < COLS)
            {
                board[0][c] = 0;
                c++;
            }
        }
        else
        {
            row--;
        }
    }
}

bool canSpawn()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentShape[row][col] == 1)
            {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow >= ROWS || boardCol < 0 || boardCol >= COLS)
                {
                    return false;
                }

                if (board[boardRow][boardCol] == 1)
                {
                    return false;
                }
            }

            col++;
        }

        row++;
    }

    return true;
}
void newPiece()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            currentShape[row][col] = nextShape[row][col];
            col++;
        }

        row++;
    }

    pieceX = 3;
    pieceY = 0;

    int randomShape = rand() % 7;

    row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            nextShape[row][col] = shapes[randomShape][row][col];
            col++;
        }

        row++;
    }
}

void resetGame()
{
    int row = 0;

    while (row < ROWS)
    {
        int col = 0;

        while (col < COLS)
        {
            board[row][col] = 0;
            col++;
        }

        row++;
    }

    score = 0;
    level = 1;
    gameOver = false;
    paused = false;
    frameCounter = 0;

    newPiece();

    if (!canSpawn())
    {
        gameOver = true;
    }
}

void rotatePiece()
{
    int rotatedShape[4][4] = {0};

    int row = 0;
    while (row < 4)
    {
        int col = 0;
        while (col < 4)
        {
            rotatedShape[col][3 - row] = currentShape[row][col];
            col++;
        }
        row++;
    }

    row = 0;
    while (row < 4)
    {
        int col = 0;
        while (col < 4)
        {
            currentShape[row][col] = rotatedShape[row][col];
            col++;
        }
        row++;
    }
}

bool canRotate()
{
    int rotatedShape[4][4] = {0};

    int row = 0;
    while (row < 4)
    {
        int col = 0;
        while (col < 4)
        {
            rotatedShape[col][3 - row] = currentShape[row][col];
            col++;
        }
        row++;
    }

    row = 0;
    while (row < 4)
    {
        int col = 0;
        while (col < 4)
        {
            if (rotatedShape[row][col] == 1)
            {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow >= ROWS || boardCol < 0 || boardCol >= COLS)
                {
                    return false;
                }

                if (board[boardRow][boardCol] == 1)
                {
                    return false;
                }
            }

            col++;
        }

        row++;
    }

    return true;
}

void drawPixel(int x, int y, int r, int g, int b)
{
    if (x >= 0 && x < img.W && y >= 0 && y < img.H)
    {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

void drawDigit(int x, int y, int digit)
{
    int numbers[10][5][3] = {
        {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}},
        {{0,1,0},{1,1,0},{0,1,0},{0,1,0},{1,1,1}},
        {{1,1,1},{0,0,1},{1,1,1},{1,0,0},{1,1,1}},
        {{1,1,1},{0,0,1},{1,1,1},{0,0,1},{1,1,1}},
        {{1,0,1},{1,0,1},{1,1,1},{0,0,1},{0,0,1}},
        {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}},
        {{1,1,1},{1,0,0},{1,1,1},{1,0,1},{1,1,1}},
        {{1,1,1},{0,0,1},{0,1,0},{0,1,0},{0,1,0}},
        {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,1,1}},
        {{1,1,1},{1,0,1},{1,1,1},{0,0,1},{1,1,1}}
    };

    int row = 0;
    while (row < 5)
    {
        int col = 0;
        while (col < 3)
        {
            if (numbers[digit][row][col] == 1)
            {
                drawPixel(x + col, y + row, 255, 255, 255);
            }

            col++;
        }

        row++;
    }
}
void drawLetter(int x, int y, char letter)
{
    int patterns[26][5][3] = {
        {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,0,1}}, // A
        {{1,1,0},{1,0,1},{1,1,0},{1,0,1},{1,1,0}}, // B
        {{1,1,1},{1,0,0},{1,0,0},{1,0,0},{1,1,1}}, // C
        {{1,1,0},{1,0,1},{1,0,1},{1,0,1},{1,1,0}}, // D
        {{1,1,1},{1,0,0},{1,1,0},{1,0,0},{1,1,1}}, // E
        {{1,1,1},{1,0,0},{1,1,0},{1,0,0},{1,0,0}}, // F
        {{1,1,1},{1,0,0},{1,0,1},{1,0,1},{1,1,1}}, // G
        {{1,0,1},{1,0,1},{1,1,1},{1,0,1},{1,0,1}}, // H
        {{1,1,1},{0,1,0},{0,1,0},{0,1,0},{1,1,1}}, // I
        {{0,0,1},{0,0,1},{0,0,1},{1,0,1},{1,1,1}}, // J
        {{1,0,1},{1,0,1},{1,1,0},{1,0,1},{1,0,1}}, // K
        {{1,0,0},{1,0,0},{1,0,0},{1,0,0},{1,1,1}}, // L
        {{1,0,1},{1,1,1},{1,1,1},{1,0,1},{1,0,1}}, // M
        {{1,0,1},{1,1,1},{1,1,1},{1,1,1},{1,0,1}}, // N
        {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}}, // O
        {{1,1,0},{1,0,1},{1,1,0},{1,0,0},{1,0,0}}, // P
        {{1,1,1},{1,0,1},{1,0,1},{1,1,1},{0,0,1}}, // Q
        {{1,1,0},{1,0,1},{1,1,0},{1,0,1},{1,0,1}}, // R
        {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}}, // S
        {{1,1,1},{0,1,0},{0,1,0},{0,1,0},{0,1,0}}, // T
        {{1,0,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}}, // U
        {{1,0,1},{1,0,1},{1,0,1},{1,0,1},{0,1,0}}, // V
        {{1,0,1},{1,0,1},{1,1,1},{1,1,1},{1,0,1}}, // W
        {{1,0,1},{1,0,1},{0,1,0},{1,0,1},{1,0,1}}, // X
        {{1,0,1},{1,0,1},{0,1,0},{0,1,0},{0,1,0}}, // Y
        {{1,1,1},{0,0,1},{0,1,0},{1,0,0},{1,1,1}}  // Z
    };

    if (letter >= 'A' && letter <= 'Z')
    {
        int index = letter - 'A';

        int row = 0;
        while (row < 5)
        {
            int col = 0;

            while (col < 3)
            {
                if (patterns[index][row][col] == 1)
                {
                    drawPixel(x + col, y + row, 255, 255, 255);
                }

                col++;
            }

            row++;
        }
    }
}void drawGameOver()
{
    // Draw GAME
    drawLetter(75, 220, 'G');
    drawLetter(80, 220, 'A');
    drawLetter(85, 220, 'M');
    drawLetter(90, 220, 'E');

    // Draw OVER
    drawLetter(110, 220, 'O');
    drawLetter(115, 220, 'V');
    drawLetter(120, 220, 'E');
    drawLetter(125, 220, 'R');

    // Draw SCORE label
    drawLetter(125, 240, 'S');
    drawLetter(130, 240, 'C');
    drawLetter(135, 240, 'O');
    drawLetter(140, 240, 'R');
    drawLetter(145, 240, 'E');

    // Draw final score digits
    int number = score;
    int digits[10];
    int count = 0;

    if (number == 0)
    {
        drawDigit(140, 250, 0);
    }
    else
    {
        while (number > 0 && count < 10)
        {
            digits[count] = number % 10;
            number /= 10;
            count++;
        }

        int x = 140;

        while (count > 0)
        {
            count--;
            drawDigit(x, 250, digits[count]);
            x += 5;
        }
    }

    // Draw HIGH SCORE label
    drawLetter(110, 310, 'H');
    drawLetter(115, 310, 'I');
    drawLetter(120, 310, 'G');
    drawLetter(125, 310, 'H');
    drawLetter(135, 310, 'S');
    drawLetter(140, 310, 'C');
    drawLetter(145, 310, 'O');
    drawLetter(150, 310, 'R');
    drawLetter(155, 310, 'E');

    // Draw high score digits
    int highNumber = highScore;
    int highDigits[10];
    int highCount = 0;

    if (highNumber == 0)
    {
        drawDigit(140, 320, 0);
    }
    else
    {
        while (highNumber > 0 && highCount < 10)
        {
            highDigits[highCount] = highNumber % 10;
            highNumber /= 10;
            highCount++;
        }

        int highX = 140;

        while (highCount > 0)
        {
            highCount--;
            drawDigit(highX, 320, highDigits[highCount]);
            highX += 5;
        }
    }

    // Draw RESTART
    drawLetter(115, 350, 'R');
    drawLetter(120, 350, 'E');
    drawLetter(125, 350, 'S');
    drawLetter(130, 350, 'T');
    drawLetter(135, 350, 'A');
    drawLetter(140, 350, 'R');
    drawLetter(145, 350, 'T');
}

void drawScore()
{
    int number = score;

    if (number == 0)
    {
        drawDigit(10, 10, 0);
        return;
    }

    int digits[10];
    int count = 0;

    while (number > 0 && count < 10)
    {
        digits[count] = number % 10;
        number = number / 10;
        count++;
    }

    int x = 10;

    while (count > 0)
    {
        count--;
        drawDigit(x, 10, digits[count]);
        x += 5;
    }
}
void loadHighScore()
{
    ifstream file("highscore.txt");

    if (file)
    {
        file >> highScore;
        file.close();
    }
}void saveHighScore()
{
    ofstream file("highscore.txt");

    if (file)
    {
        file << highScore;
        file.close();
    }
}

int main()
{
    img.W = 300;
    img.H = 600;

    srand(time(0));
loadHighScore();
   int firstShape = rand() % 7;

int row = 0;
while (row < 4)
{
    int col = 0;
    while (col < 4)
    {
        nextShape[row][col] = shapes[firstShape][row][col];
        col++;
    }
    row++;
}

newPiece();

    cout << "A: Left | D: Right | W: Rotate\n";
    cout << "S: Soft Drop | SPACE: Hard Drop\n";
    cout << "P: Pause/Resume | Q: Quit\n";

    while (display(img, 60))
    {
    if (gameOver)
{
    if (is_key_pressed('R'))
    {
        resetGame();
    }
    else
    {
        clearPicture();
        drawGameOver();
    }

    continue;
}

        // Pause and resume
        if (is_key_pressed('P'))
        {
            paused = !paused;
        }

        // Game controls and movement only work when not paused
        if (!paused)
        {
            frameCounter++;

           int fallSpeed = 30 - (level - 1) * 3;

if (fallSpeed < 5)
{
    fallSpeed = 5;
}

            // Soft drop
            if (is_key_down('S'))
            {
                fallSpeed = 3;
            }

            // Automatic falling
            if (frameCounter >= fallSpeed)
            {
                frameCounter = 0;

                if (canMoveDown())
                {
                    pieceY++;
                }
                else
                {
                    lockPiece();
                    clearRows();
                    newPiece();

                    if (!canSpawn())
                    {
                        gameOver = true;
                    }
                }
            }

            // Move left
            if (is_key_down('A') && canMoveLeft())
            {
                pieceX--;
            }

            // Move right
            if (is_key_down('D') && canMoveRight())
            {
                pieceX++;
            }

            // Rotate piece
            if (is_key_pressed('W'))
            {
                if (canRotate())
                {
                    rotatePiece();
                }
            }

            // Hard drop
            if (is_key_pressed(' '))
            {
                while (canMoveDown())
                {
                    pieceY++;
                }

                lockPiece();
                clearRows();
                newPiece();

                if (!canSpawn())
                {
                    gameOver = true;
                }

                frameCounter = 0;
            }
        }

        // Draw everything
        clearPicture();
        drawBoard();
        drawLockedBlocks();
        drawPiece();
        drawNextPiece();
        drawScore();

        // Quit game
        if (is_key_pressed('Q'))
        {
            close_display();
        }
    }

    return 0;
}

/*
Build and run on Windows:

g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm

./tetris_app.exe

Build and run on macOS:

g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib

./tetris_app

Build and run on Linux:

g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

./tetris_app
*/