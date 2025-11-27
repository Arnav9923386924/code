#include <iostream>
#include <vector>
#include <map>
using namespace std;

vector<int> goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};
map<string, bool> visited;

string stateToString(vector<int>& state) {
    string s = "";
    for (int x : state) s += to_string(x);
    return s;
}

void printPuzzle(vector<int>& state) {
    for (int i = 0; i < 9; i++) {
        if (i % 3 == 0) cout << "\n";
        cout << (state[i] == 0 ? "_" : to_string(state[i])) << " ";
    }
    cout << "\n";
}

vector<vector<int>> getNeighbors(vector<int> state) {
    vector<vector<int>> neighbors;
    int blank = 0;
    for (int i = 0; i < 9; i++) {
        if (state[i] == 0) {
            blank = i;
            break;
        }
    }

    vector<int> moves;
    if (blank >= 3) moves.push_back(blank - 3);     // Up
    if (blank < 6) moves.push_back(blank + 3);      // Down
    if (blank % 3 != 0) moves.push_back(blank - 1); // Left
    if (blank % 3 != 2) moves.push_back(blank + 1); // Right

    for (int m : moves) {
        vector<int> newState = state;
        swap(newState[blank], newState[m]);
        neighbors.push_back(newState);
    }
    return neighbors;
}

bool dfs(vector<int>& state) {
    string stateStr = stateToString(state);

    if (visited[stateStr]) return false;
    visited[stateStr] = true;

    if (state == goal) {
        cout << "Final state:";
        printPuzzle(state);
        return true;
    }

    vector<vector<int>> neighbors = getNeighbors(state);
    for (auto neighbor : neighbors) {
        if (dfs(neighbor)) return true; // recursive call
    }
    return false;
}

int main() {
    vector<int> puzzle = {1, 2, 3, 4, 0, 6, 7, 5, 8};
    cout << "Start state:";
    printPuzzle(puzzle);
    dfs(puzzle);
    return 0;
}