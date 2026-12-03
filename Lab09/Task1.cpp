//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    int a[3][4];

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 4; j++) {

            cout << "Enter element [" << i << "][" << j << "]: ";
            cin >> a[i][j];

        }

    }

    cout << "Matrix:" << endl;
    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 4; j++)

            cout << a[i][j] << " ";

        cout << endl;
        
    }

    return 0;

}
