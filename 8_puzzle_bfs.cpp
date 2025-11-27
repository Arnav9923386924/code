#include <iostream>
#include <vector>
#include <queue>
#include <map>
using namespace std;

vector<int> goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};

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

bool bfs(vector<int> start) {
    queue<vector<int>> q;
    map<string, bool> visited;

    q.push(start);

    while (!q.empty()) {
        vector<int> current = q.front();
        q.pop();

        string currentStr = stateToString(current);
        if (visited[currentStr]) continue;
        visited[currentStr] = true;

        if (current == goal) {
            cout << "Final state:";
            printPuzzle(current);
            return true;
        }

        vector<vector<int>> neighbors = getNeighbors(current);
        for (auto neighbor : neighbors) {
            string neighborStr = stateToString(neighbor);
            if (!visited[neighborStr]) {
                q.push(neighbor);
            }
        }
    }
    return false;
}

int main() {
    vector<int> puzzle = {1, 2, 3, 4, 0, 6, 7, 5, 8};
    cout << "Start state:";
    printPuzzle(puzzle);
    bfs(puzzle);
    return 0;
}