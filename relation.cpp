#include <iostream>
#include <map>
#include <vector>
#include <string>
using namespace std;

map<string, string> father;
map<string, string> mother;
map<string, vector<string>> children;

void addRelation(string f, string m, string c) {
    father[c] = f;
    mother[c] = m;
    children[f].push_back(c);
    children[m].push_back(c);
}

void getFather(string name) {
    if (father.find(name) != father.end())
        cout << "Father of " << name << " is " << father[name] << endl;
    else
        cout << "Father not found.\n";
}

void getMother(string name) {
    if (mother.find(name) != mother.end())
        cout << "Mother of " << name << " is " << mother[name] << endl;
    else
        cout << "Mother not found.\n";
}

void getChildren(string name) {
    if (children.find(name) != children.end()) {
        cout << "Children of " << name << ": ";
        for (string c : children[name]) cout << c << " ";
        cout << endl;
    } else
        cout << "No children found.\n";
}

void getSiblings(string name) {
    if (father.find(name) == father.end() && mother.find(name) == mother.end()) {
        cout << "No siblings found.\n";
        return;
    }
    string f = father[name], m = mother[name];
    cout << "Siblings of " << name << ": ";
    for (string s : children[f]) {
        if (s != name) cout << s << " ";
    }
    for (string s : children[m]) {
        if (s != name && father[s] != f) cout << s << " ";
    }
    cout << endl;
}

int main() {
    // Knowledge base setup
    addRelation("John", "Mary", "Mike");
    addRelation("John", "Mary", "Anna");
    addRelation("Mike", "Sara", "Sam");
    addRelation("Mike", "Sara", "Lily");

    int choice;
    string name;
    while (true) {
        cout << "\n1. Father of X\n2. Mother of X\n3. Children of X\n4. Siblings of X\n5. Exit\nChoice: ";
        cin >> choice;

        if (choice == 5) break;
        cout << "Enter name: ";
        cin >> name;

        if (choice == 1) getFather(name);
        else if (choice == 2) getMother(name);
        else if (choice == 3) getChildren(name);
        else if (choice == 4) getSiblings(name);
        else cout << "Invalid choice.\n";
    }
    return 0;
}