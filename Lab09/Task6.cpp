//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    int a[4][4][4];
    int sum = 0;
    double avg;

    cout << "Enter 64 elements:" << endl;
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                cin >> a[k][i][j];
            }
        }
    }

    for (int k = 0; k < 4; k++) {

        cout << "Layer " << k << ":" << endl;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++)
                cout << a[k][i][j] << "\t";
            cout << endl;
        }
        cout << endl;
        
    }

    for (int k = 0; k < 4; k++)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                sum = sum + a[k][i][j];

    avg = sum / 64.0;

    cout << "Sum = " << sum << endl;
    cout << "Average = " << avg << endl;

    return 0;

}
