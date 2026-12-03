//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    int a[4][4], x;
    bool found = false;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            cout << "Enter element [" << i << "][" << j << "]: ";
            cin >> a[i][j];

        }
    }

    cout << "Enter element to search: ";
    cin >> x;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (a[i][j] == x) {
                
                cout << "Found at position (row, column): (" << i << ", " << j << ")" << endl;
                found = true;
                
            }
        }
    }

    if (!found)
        cout << "Element not found" << endl;

    return 0;

}
