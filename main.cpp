#include <iostream>
#include <fstream>
#include <sstream>
#include "Heap.h"
using namespace std;

int main() {
    Heap H;

    ifstream file("mlb2015new.csv");
    if (!file.is_open()) {
        cerr << "Error opening CSV file.\n";
        return 1;
    }

    string line;
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string teamID, winsStr, attStr;

        getline(ss, teamID, ',');
        getline(ss, winsStr, ',');
        getline(ss, attStr, ',');

        Team T;
        T.teamID = teamID;
        T.wins = stoi(winsStr);
        T.attendance = stoi(attStr);

        H.insert(T);
    }

    file.close();

    int k;
    cout << "Enter K (number of top winning teams to display): ";
    cin >> k;

    cout << "\nTop " << k << " Teams by Wins:\n";
    cout << "-------------------------------------\n";

    for (int i = 0; i < k && !H.empty(); i++) {
        Team top = H.extractMax();
        cout << top.teamID 
             << "  | Wins: " << top.wins 
             << " | Attendance: " << top.attendance 
             << endl;
    }

    return 0;
}
