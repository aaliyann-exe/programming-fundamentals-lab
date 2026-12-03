#include <iostream>
using namespace std;

int main() {
    int score[5];
    int sum = 0;
    float avg;
    int highest = 0;

    for (int k = 0; k < 5; k++) {
        cout << "Type score for course " << k + 1 << ": ";
        cin >> score[k];
        while (score[k] < 0 || score[k] > 100) {
            cout << "Wrong value, try again: ";
            cin >> score[k];
        }
        sum = sum + score[k];
        if (score[k] > highest)
            highest = score[k];
    }

    avg = sum / 5.0;

    cout << "Sum of scores = " << sum << endl;
    cout << "Avg = " << avg << endl;
    cout << "Highest = " << highest << endl;

    if (avg >= 85) {
        cout << "Your grade is A" << endl;
    } else if (avg >= 70) {
        cout << "Your grade is B" << endl;
    } else if (avg >= 55) {
        cout << "Your grade is C" << endl;
    } else if (avg >= 40) {
        cout << "Your grade is D" << endl;
    } else {
        cout << "Your grade is F" << endl;
    }

    return 0;
}
