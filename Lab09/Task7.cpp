//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    int a[3][3], b[3][3], p[3][3], s[3][3];

    cout << "Enter elements of matrix A:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            cout << "A[" << i << "][" << j << "]: ";
            cin >> a[i][j];

        }
    }

    cout << "Enter elements of matrix B:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            cout << "B[" << i << "][" << j << "]: ";
            cin >> b[i][j];

        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            p[i][j] = 0;
            for (int k = 0; k < 3; k++)
                p[i][j] = p[i][j] + a[i][k] * b[k][j];
            
        }
    }

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            s[i][j] = a[i][j] + b[i][j];

    cout << "Product (A x B):" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            cout << p[i][j] << "\t";
        cout << endl;
    }

    cout << "Sum (A + B):" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            cout << s[i][j] << "\t";
        cout << endl;
    }

    return 0;

}
