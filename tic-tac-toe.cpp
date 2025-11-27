#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Example for Tic-Tac-Toe (0 = empty, 1 = AI, -1 = human)
const int AI = 1;
const int HUMAN = -1;
const int BOARD_SIZE = 3;

struct Move {
    int row, col;
};

// Check for winner
int evaluate(const vector<vector<int>>& board) {
    // Rows, columns, diagonals
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (abs(board[i][0] + board[i][1] + board[i][2]) == 3)
            return board[i][0];
        if (abs(board[0][i] + board[1][i] + board[2][i]) == 3)
            return board[0][i];
    }
    if (abs(board[0][0] + board[1][1] + board[2][2]) == 3)
        return board[0][0];
    if (abs(board[0][2] + board[1][1] + board[2][0]) == 3)
        return board[0][2];

    // Check for draw
    bool draw = true;
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == 0)
                draw = false;
    if (draw)
        return 0; // Draw
    return 99;    // Not terminal
}

// Minimax recursion
int minimax(vector<vector<int>>& board, int depth, bool isAI) {
    int score = evaluate(board);
    if (score != 99) // Terminal node
        return score * (10 - depth);

    int bestValue = isAI ? -1000 : 1000;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                board[i][j] = isAI ? AI : HUMAN;
                int value = minimax(board, depth + 1, !isAI);
                if (isAI)
                    bestValue = max(bestValue, value);
                else
                    bestValue = min(bestValue, value);
                board[i][j] = 0;
            }
        }
    }
    return bestValue;
}

// Find best move
Move findBestMove(vector<vector<int>>& board) {
    int bestValue = -1000;
    Move bestMove = {-1, -1};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                board[i][j] = AI;
                int moveValue = minimax(board, 0, false);
                board[i][j] = 0;
                if (moveValue > bestValue) {
                    bestValue = moveValue;
                    bestMove = {i, j};
                }
            }
        }
    }
    return bestMove;
}

// Usage Example
int main() {
    vector<vector<int>> board = {{1, 0, -1},
                                 {0, 1, 0},
                                 {0, 0, -1}};
    Move aiMove = findBestMove(board);
    cout << "Best Move: Row " << aiMove.row << ", Col " << aiMove.col << endl;
    return 0;
}
