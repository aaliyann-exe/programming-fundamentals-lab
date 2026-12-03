//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    const int SLOTS = 10;
    int cars[SLOTS];

    cout << "Enter car numbers (0 for empty slot):" << endl;
    for (int i = 0; i < SLOTS; i++) {
        cout << "Slot " << i + 1 << ": ";
        cin >> cars[i];
    }

    int carNo;
    cout << "Enter car number to search: ";
    cin >> carNo;

    bool found = false;
    for (int i = 0; i < SLOTS; i++) {
        if (cars[i] == carNo) {
            cout << "Car is parked in slot " << i + 1 << endl;
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Car not found" << endl;

    int empty = 0;
    for (int i = 0; i < SLOTS; i++) {
        if (cars[i] == 0)
            empty++;
    }
    cout << "Empty slots = " << empty << endl;

    return 0;

}
