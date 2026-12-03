//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    const int OVERS = 10;
    int runs[OVERS];

    for (int i = 0; i < OVERS; i++) {
        cout << "Enter runs of over " << i + 1 << ": ";
        cin >> runs[i];
    }

    int total = 0;
    for (int i = 0; i < OVERS; i++) {
        total += runs[i];
    }
    double average = (double)total / OVERS;

    int highest = runs[0], lowest = runs[0];
    int highOver = 1, lowOver = 1;
    for (int i = 1; i < OVERS; i++) {
        if (runs[i] > highest) {
            highest = runs[i];
            highOver = i + 1;
        }
        if (runs[i] < lowest) {
            lowest = runs[i];
            lowOver = i + 1;
        }
    }

    int count = 0;
    for (int i = 0; i < OVERS; i++) {
        if (runs[i] >= 10)
            count++;
    }

    cout << endl;
    cout << "Total runs = " << total << endl;
    cout << "Average per over = " << average << endl;
    cout << "Highest runs = " << highest << " (Over " << highOver << ")" << endl;
    cout << "Lowest runs = " << lowest << " (Over " << lowOver << ")" << endl;
    cout << "Overs with 10 or more runs = " << count << endl;

    return 0;

}
