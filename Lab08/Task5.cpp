//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

int main() {

    const int SIZE = 20;
    int arr[SIZE];
    int n;

    cout << "Enter how many numbers (max 20): ";
    cin >> n;
    while (n < 1 || n > SIZE) {
        cout << "Please enter between 1 and 20: ";
        cin >> n;
    }

    cout << "Enter the numbers: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int mostNum = arr[0];
    int maxCount = 0;

    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (arr[j] == arr[i])
                count++;
        }
        if (count > maxCount) {
            maxCount = count;
            mostNum = arr[i];
        }
    }

    cout << "Most appeared number in array is " << mostNum << " and is appeared " << maxCount << " time in array" << endl;

    return 0;

}
