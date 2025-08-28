// core.cpp
#include "core.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <vector>

// Minimax function declaration to be used by the Board class
int minimax(Board& b, int depth, bool isMax);

Board::Board() {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            board[i][j] = '\0'; // Initialize with null character
}

char Board::getCell(int row, int col) const {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE)
        return board[row][col];
    return '\0';
}

void Board::setCell(int i, int j, char val) {
    if (i >= 0 && i < SIZE && j >= 0 && j < SIZE)
        board[i][j] = val;
}

bool Board::makeMove(int row, int col, char player) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != '\0')
        return false;
    board[row][col] = player;
    return true;
}

bool Board::isMovesLeft() const {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (board[i][j] == '\0')
                return true;
    return false;
}

int Board::evaluate() const {
    for (int i = 0; i < SIZE; ++i) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '\0')
            return board[i][0] == 'O' ? 10 : -10;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != '\0')
            return board[0][i] == 'O' ? 10 : -10;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '\0')
        return board[0][0] == 'O' ? 10 : -10;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '\0')
        return board[0][2] == 'O' ? 10 : -10;

    return 0;
}

char Board::checkWinner() const {
    int score = evaluate();
    if (score == 10) return 'O';
    if (score == -10) return 'X';
    return '\0';
}

std::pair<int, int> Board::findBestMove() {
    int bestVal = std::numeric_limits<int>::min();
    std::pair<int, int> bestMove = {-1, -1};

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == '\0') {
                board[i][j] = 'O';
                int moveVal = minimax(*this, 0, false);
                board[i][j] = '\0';
                if (moveVal > bestVal) {
                    bestVal = moveVal;
                    bestMove = {i, j};
                }
            }
        }
    }
    return bestMove;
}

int minimax(Board& b, int depth, bool isMax) {
    int score = b.evaluate();
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!b.isMovesLeft()) return 0;

    if (isMax) {
        int best = std::numeric_limits<int>::min();
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (b.getCell(i, j) == '\0') {
                    b.setCell(i, j, 'O');
                    best = std::max(best, minimax(b, depth + 1, false));
                    b.setCell(i, j, '\0');
                }
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (b.getCell(i, j) == '\0') {
                    b.setCell(i, j, 'X');
                    best = std::min(best, minimax(b, depth + 1, true));
                    b.setCell(i, j, '\0');
                }
            }
        }
        return best;
    }
}

std::vector<std::pair<int, int>> Board::getWinningCells() const {
    std::vector<std::pair<int, int>> winningLine;
    // Check rows
    for (int i = 0; i < SIZE; ++i) {
        if (board[i][0] != '\0' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            winningLine.push_back({i, 0});
            winningLine.push_back({i, 1});
            winningLine.push_back({i, 2});
            return winningLine;
        }
    }

    // Check columns
    for (int i = 0; i < SIZE; ++i) {
        if (board[0][i] != '\0' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            winningLine.push_back({0, i});
            winningLine.push_back({1, i});
            winningLine.push_back({2, i});
            return winningLine;
        }
    }

    // Check diagonals
    if (board[0][0] != '\0' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        winningLine.push_back({0, 0});
        winningLine.push_back({1, 1});
        winningLine.push_back({2, 2});
        return winningLine;
    }

    if (board[0][2] != '\0' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        winningLine.push_back({0, 2});
        winningLine.push_back({1, 1});
        winningLine.push_back({2, 0});
        return winningLine;
    }

    return {}; // Return empty vector if no winning line
}
void Board::reset() {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            board[i][j] = '\0';
}