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

    vector<char> attendance;
    int n;
    int presents = 0, absents = 0;

    cout << "Enter number of lectures: ";
    n = readNumber();
    while (n <= 0) {
        cout << "Lectures must be more than 0, re-enter: ";
        n = readNumber();
    }

    for (int i = 0; i < n; i++) {

        char mark;
        cout << "Lecture " << i + 1 << " (P/A): ";
        cin >> mark;

        while (mark != 'P' && mark != 'p' && mark != 'A' && mark != 'a') {
            cout << "Invalid, enter P or A: ";
            cin >> mark;
        }

        if (mark == 'p')
            mark = 'P';
        else if (mark == 'a')
            mark = 'A';

        attendance.push_back(mark);

    }

    for (char mark : attendance) {
        if (mark == 'P')
            presents++;
        else
            absents++;
    }

    double percentage = (double)presents / attendance.size() * 100;

    cout << "\nPresents: " << presents << endl;
    cout << "Absents: " << absents << endl;
    cout << "Attendance: " << percentage << "%" << endl;

    if (absents == 0) {
        cout << "Full attendance!" << endl;
    }
    else {
        cout << "Absent in lectures: ";
        for (int i = 0; i < attendance.size(); i++) {
            if (attendance[i] == 'A')
                cout << i + 1 << " ";
        }
        cout << endl;
    }

    if (percentage >= 75)
        cout << "Eligible" << endl;
    else
        cout << "Short attendance: not eligible" << endl;

    return 0;

}
