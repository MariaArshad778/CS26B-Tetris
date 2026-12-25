#include <ctime>
#include <cstdlib>
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;

int board[ROWS][COLS] = {0};
bool gameOver = false;
int pieceX = 4;
int pieceY = 0;
int frameCounter = 0;
int currentShape[4][4] = {
    {1, 1, 0, 0},
    {1, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
};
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
                if (board[row][4 + col] == 1)
                {
                    return false;
                }
            }

            col++;
        }

        row++;
    }

    return true;
}void newPiece()
{
    int randomShape = rand() % 7;

    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            currentShape[row][col] = shapes[randomShape][row][col];

            col++;
        }

        row++;
    }

    pieceX = 3;
    pieceY = 0;
}
int main()
{
    img.W = 300;
    img.H = 600;
srand(time(0));
newPiece();
    cout << "A: Left | D: Right | Q: Quit\n";

   while (display(img, 60))
{
    if (gameOver)
    {
        break;
    }

    frameCounter++;

       if (frameCounter >= 30)
{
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
    frameCounter = 0;
}

       if (is_key_down('A') && canMoveLeft())
{
    pieceX--;
}

if (is_key_down('D') && canMoveRight())
{
    pieceX++;
}
clearPicture();
drawBoard();
drawLockedBlocks();
drawPiece();

        if (is_key_pressed('Q'))
        {
            close_display();
        }
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
