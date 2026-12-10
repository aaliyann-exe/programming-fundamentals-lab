#include<iostream>
#include<vector>
using namespace std;

double readNumber() {

    double value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, enter a number: ";
    }
    return value;

}

void sortDescending(vector<double> &marks) {

    for (int i = 0; i < marks.size() - 1; i++) {
        for (int j = 0; j < marks.size() - 1 - i; j++) {
            if (marks[j] < marks[j + 1]) {
                double temp = marks[j];
                marks[j] = marks[j + 1];
                marks[j + 1] = temp;
            }
        }
    }

}

int main() {

    vector<double> marks;
    double m;

    cout << "Enter marks (-1 to stop): ";
    m = readNumber();

    while (m != -1) {
        if (m < 0 || m > 100)
            cout << m << " rejected (must be 0-100)" << endl;
        else
            marks.push_back(m);
        m = readNumber();
    }

    if (marks.empty()) {
        cout << "No marks entered." << endl;
        return 0;
    }

    double sum = 0;
    int highest = 0;

    for (int i = 0; i < marks.size(); i++) {
        sum += marks[i];
        if (marks[i] > marks[highest])
            highest = i;
    }

    double average = sum / marks.size();
    int aboveAverage = 0;

    for (double x : marks) {
        if (x > average)
            aboveAverage++;
    }

    cout << "Students: " << marks.size() << endl;
    cout << "Average: " << average << endl;
    cout << "Highest: " << marks[highest] << " (student " << highest + 1 << ")" << endl;
    cout << "Above average: " << aboveAverage << endl;

    sortDescending(marks);

    cout << "Rank list: ";
    for (double x : marks)
        cout << x << " ";
    cout << endl;

    return 0;

}
