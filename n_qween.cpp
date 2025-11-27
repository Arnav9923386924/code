#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    bool isSafe1(int rows, int cols, vector<string> &board, int n) {
        int duprow = rows;
        int dupcol = cols;

        while (rows >= 0 && cols >= 0) {
            if (board[rows][cols] == 'Q') return false;
            rows--;
            cols--;
        }

        rows = duprow;
        cols = dupcol;
        while (cols >= 0) {
            if (board[rows][cols] == 'Q') return false;
            cols--;
        }

        rows = duprow;
        cols = dupcol;
        while (rows < n && cols >= 0) {
            if (board[rows][cols] == 'Q') return false;
            rows++;
            cols--;
        }

        return true;
    }

    void solve(int cols, vector<vector<string>> &ans, vector<string> &board, int n) {
        if (cols == n) {
            ans.push_back(board);
            return;
        }

        for (int rows = 0; rows < n; rows++) {
            if (isSafe1(rows, cols, board, n)) {
                board[rows][cols] = 'Q';
                solve(cols + 1, ans, board, n);
                board[rows][cols] = '.';
            }
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;
        vector<string> board(n);
        string s(n, '.');

        for (int i = 0; i < n; i++) {
            board[i] = s;
        }

        solve(0, ans, board, n);
        return ans;
    }
};

int main() {
    int n;
    cout << "Enter value of N: ";
    cin >> n;

    Solution obj;
    vector<vector<string>> solutions = obj.solveNQueens(n);

    cout << "\nNumber of solutions: " << solutions.size() << "\n\n";

    for (int i = 0; i < solutions.size(); i++) {
        cout << "Solution " << i + 1 << ":\n";
        for (string row : solutions[i]) {
            cout << row << endl;
        }
        cout << endl;
    }

    return 0;
}
