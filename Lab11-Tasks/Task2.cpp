#include<iostream>
using namespace std;

int main() {

    int n;
    cout << "Enter total number of employees: ";
    cin >> n;

    int arr[n];

    for (int i = 0; i < n; i++) {
        cout << "Enter employee number " << i + 1 << ": ";
        cin >> arr[i];

        if (arr[i] <= 0) {
            cout << "Employee number must be positive!" << endl;
            i--;
            continue;
        }

        bool found = false;
        for (int j = 0; j < i; j++) {
            if (arr[j] == arr[i]) {
                found = true;
            }
        }

        if (found == true) {
            cout << "Employee number already exists!" << endl;
            i--;
        }
    }

    cout << "\nEmployee numbers are:" << endl;
    for (int i = 0; i < n; i++) {
        cout << arr[i] << endl;
    }

    return 0;

}
