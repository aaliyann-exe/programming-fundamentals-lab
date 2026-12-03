//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    int a[7], b[7];

    cout << "Enter 7 elements of array 1: ";
    for (int i = 0; i < 7; i++)
        cin >> a[i];

    cout << "Enter 7 elements of array 2: ";
    for (int i = 0; i < 7; i++)
        cin >> b[i];

    cout << "Array 1: ";
    for (int i = 0; i < 7; i++)
        cout << a[i] << " ";
    cout << endl;

    cout << "Array 2: ";
    for (int i = 0; i < 7; i++)
        cout << b[i] << " ";
    cout << endl;

    cout << "Common elements: ";
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            
            if (a[i] == b[j]) {
                cout << a[i] << " ";
                break;
            }
            
        }
    }
    cout << endl;

    return 0;

}
