
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include "picture.h"
#include "helper.h"
using namespace std;
                   Picture img;
                           const int ROWS = 20;
const int COLS = 10;
          int board[ROWS][COLS] = {0};
                  bool gameOver = false;
bool paused = false;
int pieceX = 3;
               int pieceY = 0;
                int frameCounter = 0;
int score = 0;
int level = 1;
            int highScore = 0;
int currentShape[4][4] = {0};
                            int nextShape[4][4] = {0};
               int shapes[7][4][4] =
                    {
    {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,1,1},{0,0,0,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,0,0,0},{1,1,0,0},{0,0,0,0}},
    {{0,1,0,0},{0,1,0,0},{1,1,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}
};
                      void saveHighScore()
                    {
                 ofstream file("highscore.txt");
    if (file)
                    {
        file << highScore;
                                  file.close();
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
                      int numbers[10][5][3] =
    {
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
                     if (digit < 0 || digit > 9)
        return;
                       int row = 0;
    while (row < 5)
    {    
        int col = 0;
                           while (col < 3)
        {
                            if (numbers[digit][row][col] == 1)
                drawPixel(x + col, y + row, 255, 255, 255);
                              col++;
        }
                         row++;
                         }
}
void drawLetter(int x, int y, char letter)
{
                           int patterns[26][5][3] =
    {
        {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,0,1}},
        {{1,1,0},{1,0,1},{1,1,0},{1,0,1},{1,1,0}},
        {{1,1,1},{1,0,0},{1,0,0},{1,0,0},{1,1,1}},
        {{1,1,0},{1,0,1},{1,0,1},{1,0,1},{1,1,0}},
        {{1,1,1},{1,0,0},{1,1,0},{1,0,0},{1,1,1}},
        {{1,1,1},{1,0,0},{1,1,0},{1,0,0},{1,0,0}},
        {{1,1,1},{1,0,0},{1,0,1},{1,0,1},{1,1,1}},
        {{1,0,1},{1,0,1},{1,1,1},{1,0,1},{1,0,1}},
        {{1,1,1},{0,1,0},{0,1,0},{0,1,0},{1,1,1}},
        {{0,0,1},{0,0,1},{0,0,1},{1,0,1},{1,1,1}},
        {{1,0,1},{1,0,1},{1,1,0},{1,0,1},{1,0,1}},
        {{1,0,0},{1,0,0},{1,0,0},{1,0,0},{1,1,1}},
        {{1,0,1},{1,1,1},{1,1,1},{1,0,1},{1,0,1}},
        {{1,0,1},{1,1,1},{1,1,1},{1,1,1},{1,0,1}},
        {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}},
        {{1,1,0},{1,0,1},{1,1,0},{1,0,0},{1,0,0}},
        {{1,1,1},{1,0,1},{1,0,1},{1,1,1},{0,0,1}},
        {{1,1,0},{1,0,1},{1,1,0},{1,0,1},{1,0,1}},
        {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}},
        {{1,1,1},{0,1,0},{0,1,0},{0,1,0},{0,1,0}},
        {{1,0,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}},
        {{1,0,1},{1,0,1},{1,0,1},{1,0,1},{0,1,0}},
        {{1,0,1},{1,0,1},{1,1,1},{1,1,1},{1,0,1}},
        {{1,0,1},{1,0,1},{0,1,0},{1,0,1},{1,0,1}},
        {{1,0,1},{1,0,1},{0,1,0},{0,1,0},{0,1,0}},
        {{1,1,1},{0,0,1},{0,1,0},{1,0,0},{1,1,1}}
    };
    if (letter < 'A' || letter > 'Z')
        return;
                         int index = letter - 'A';
    int row = 0;
    while (row < 5)
                          {
                           int col = 0;
        while (col < 3)
                            {
            if (patterns[index][row][col] == 1)
                                drawPixel(x + col, y + row, 255, 255, 255);
            col++;
        }
        row++;
    }
}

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
                drawPixel(x + i, y, 255, 255, 255);
                drawPixel(x + i, y + cellSize - 1, 255, 255, 255);
                drawPixel(x, y + i, 255, 255, 255);
                drawPixel(x + cellSize - 1, y + i, 255, 255, 255);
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
                        drawPixel(x + j, y + i, 255, 255, 0);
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
                        drawPixel(x + j, y + i, 255, 255, 0);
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
                int x = col * cellSize;
                int y = row * cellSize;

                int i = 1;
                while (i < cellSize - 1)
                {
                    int j = 1;
                    while (j < cellSize - 1)
                    {
                        drawPixel(x + j, y + i, 255, 255, 0);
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
                    return false;

                if (row == 3 || currentShape[row + 1][col] == 0)
                {
                    if (board[nextRow][boardCol] == 1)
                        return false;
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
                    return false;

                if (col == 0 || currentShape[row][col - 1] == 0)
                {
                    if (board[boardRow][nextCol] == 1)
                        return false;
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
                    return false;

                if (col == 3 || currentShape[row][col + 1] == 0)
                {
                    if (board[boardRow][nextCol] == 1)
                        return false;
                }
            }
            col++;
        }
        row++;
    }
    return true;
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
                    return false;

                if (board[boardRow][boardCol] == 1)
                    return false;
            }
            col++;
        }
        row++;
    }
    return true;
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
                board[pieceY + row][pieceX + col] = 1;
            col++;
        }
        row++;
    }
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
                full = false;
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
                    return false;

                if (board[boardRow][boardCol] == 1)
                    return false;
                                        }
            col++;
        }
        row++;
    }
    return true;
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
void drawScore()
{
               int number = score; 
    int digits[10];
                       int count = 0;
    if (number == 0)
          {
        drawDigit(10, 10, 0);
        return;
                          }
                      while (number > 0 && count < 10)
    {
                           digits[count] = number % 10;
        number /= 10;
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
void drawLevel()
                     {
                          drawLetter(200, 180, 'L');
    drawLetter(205, 180, 'V');
                     drawLetter(210, 180, 'L');
    int number = level;
                     int digits[10];
    int count = 0;
                 while (number > 0 && count < 10)
                  {
                            digits[count] = number % 10;
        number /= 10;
        count++;
    }
                          int x = 205;

                     while (count > 0)
    {
        count--;
                          drawDigit(x, 190, digits[count]);
        x += 5;
                      }
                           }
void drawPaused()
{
    drawLetter(105, 250, 'P');
                    drawLetter(110, 250, 'A');
    drawLetter(115, 250, 'U');
                       drawLetter(120, 250, 'S');
    drawLetter(125, 250, 'E');
                 drawLetter(130, 250, 'D');
}
void drawGameOver()
{
                   drawLetter(75, 220, 'G');
    drawLetter(80, 220, 'A');
                       drawLetter(85, 220, 'M');
    drawLetter(90, 220, 'E');
                 drawLetter(110, 220, 'O');
    drawLetter(115, 220, 'V');
                               drawLetter(120, 220, 'E');
    drawLetter(125, 220, 'R');
                                  drawLetter(125, 240, 'S');
               drawLetter(130, 240, 'C');
    drawLetter(135, 240, 'O');
                        drawLetter(140, 240, 'R');
    drawLetter(145, 240, 'E');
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

    drawLetter(110, 310, 'H');
                              drawLetter(115, 310, 'I');
                     drawLetter(120, 310, 'G');
    drawLetter(125, 310, 'H');
                 drawLetter(135, 310, 'S');
    drawLetter(140, 310, 'C');
                          drawLetter(145, 310, 'O');
    drawLetter(150, 310, 'R');
          drawLetter(155, 310, 'E');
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
    drawLetter(115, 350, 'R');
                       drawLetter(120, 350, 'E');
                drawLetter(125, 350, 'S');
    drawLetter(130, 350, 'T');
                       drawLetter(135, 350, 'A');
    drawLetter(140, 350, 'R');
    drawLetter(145, 350, 'T');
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
                     gameOver = true;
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
               cout << "P: Pause/Resume | R: Restart | Q: Quit\n";
                        while (display(img, 60))
    {
        frameCounter++;
        if (gameOver)
        {
                          if (is_key_pressed('R'))
                resetGame();
            else
            {
                                     clearPicture();
                drawGameOver();
                                }
            continue;
                           }

                                      if (is_key_pressed('P'))
            paused = !paused;
        if (paused)
                         {
            clearPicture();
                      drawBoard();
                         drawLockedBlocks();
                 drawPiece();
            drawNextPiece();
                    drawScore();
            drawLevel();
            drawPaused();
            continue;
        }
                                  int fallSpeed = 30 - (level - 1) * 3;
        if (fallSpeed < 5)
                                   fallSpeed = 5;
        if (is_key_down('S'))
            fallSpeed = 3;
                           if (frameCounter >= fallSpeed)
                          {
            frameCounter = 0;
                                if (canMoveDown())
                pieceY++;
            else
            {
                lockPiece();
                              clearRows();
                newPiece();
                                if (!canSpawn())
                    gameOver = true;
                             }
        }
                             if (is_key_down('A') && canMoveLeft())
            pieceX--;
        if (is_key_down('D') && canMoveRight())
                          pieceX++;
        if (is_key_pressed('W') && canRotate())
                         rotatePiece();
                          if (is_key_pressed(' '))
                   {
            while (canMoveDown())
                                pieceY++;
                      lockPiece();
            clearRows();
                       newPiece();
                                if (!canSpawn())
                gameOver = true;
                           frameCounter = 0;
        }
        clearPicture();
                          drawBoard();
                drawLockedBlocks();
        drawPiece();
        drawNextPiece();
                      drawScore();
        drawLevel();
        if (is_key_pressed('Q'))
                      close_display();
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