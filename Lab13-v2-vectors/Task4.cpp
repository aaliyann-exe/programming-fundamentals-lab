#include<iostream>
#include<vector>
using namespace std;

void displayReadings(const vector<double> &readings) {
    for (double r : readings)
        cout << r << " ";
    cout << endl;
}

int main() {

    vector<double> readings = {12.5, -3, 14.2, 15.0, -1, 13.8, 16.4};
    int corrected = 0;

    cout << "Original : ";
    displayReadings(readings);

    for (double &r : readings) {
        if (r < 0) {
            r = 0;
            corrected++;
        }
    }

    for (int i = 0; i < readings.size(); i++) {
        readings.at(i) = readings.at(i) * 1.05;
    }

    cout << "Corrected: ";
    displayReadings(readings);
    cout << "Readings corrected: " << corrected << endl;

    return 0;

}
