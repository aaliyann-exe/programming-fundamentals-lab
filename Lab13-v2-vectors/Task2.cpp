#include<iostream>
#include<vector>
using namespace std;

int readNumber() {

    int value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, enter a number: ";
    }
    return value;

}

int main() {

    vector<int> over(6);
    int total = 0, dots = 0, boundaries = 0;
    int ball;

    cout << "Enter runs for 6 balls: ";
    for (int i = 0; i < over.size(); i++) {
        over[i] = readNumber();
        while (over[i] < 0 || over[i] > 6) {
            cout << "Invalid runs for ball " << i + 1 << ", re-enter: ";
            over[i] = readNumber();
        }
    }

    for (int runs : over) {
        total += runs;
        if (runs == 0)
            dots++;
        if (runs == 4 || runs == 6)
            boundaries++;
    }

    cout << "Total runs: " << total << endl;
    cout << "Dot balls: " << dots << endl;
    cout << "Boundaries: " << boundaries << endl;

    cout << "Umpire asks for ball number (1-6): ";
    ball = readNumber();

    // at() is safer than [] here because the ball number comes from the user.
    // With a wrong index, at() stops with an out_of_range error,
    // but [] silently reads garbage memory.
    if (ball >= 1 && ball <= 6)
        cout << "Ball " << ball << ": " << over.at(ball - 1) << " run(s)" << endl;
    else
        cout << "No such ball in this over." << endl;

    return 0;

}
