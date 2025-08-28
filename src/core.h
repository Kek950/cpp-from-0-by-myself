// core.h
#ifndef CORE_H
#define CORE_H

#include <utility>
#include <vector>

class Board {
private:
    static const int SIZE = 3;
    char board[SIZE][SIZE];

public:
    Board();
    void print() const; // For debugging
    bool isMovesLeft() const;
    int evaluate() const;
    bool makeMove(int move, char player);
    bool makeMove(int row, int col, char player); // Overloaded for GUI
    char getCell(int row, int col) const;
    void setCell(int i, int j, char val);
    char checkWinner() const; // For GUI
    std::pair<int, int> findBestMove();
    std::vector<std::pair<int, int>> getWinningCells() const;
    void reset();
};

#endif