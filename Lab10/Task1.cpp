#include<iostream>
using namespace std;
int main() {

    int SIZE;

    cout << "Enter size of array: ";
    cin >> SIZE;

    int arr[SIZE];
    
    for(int i = 0; i < SIZE; i++) {
        cout << "Enter elements of array: ";
        cin >> arr[i];
    }
    
    cout << "Array elements:" << endl;
    for(int i = 0; i < SIZE; i++) {
        cout << arr[i] << "\t";
    }

    int isRunning = 1;

    while(isRunning == 1) {
        
        int low = 0, high = SIZE - 1;
        int key;
        
        cout << "\nEnter key: ";
        cin >> key;

        int pos = -1;
        int m;
        
        while(low <= high) {
            m = low + (high - low)/2;

            if(arr[m] == key) {
                pos = m;
                break;
            }

            else if(key < arr[m])
                high = m - 1;

            else if(key > arr[m])
                low = m + 1;
        }

        if (pos != -1)
            cout << "Found at index: " << pos;
        else
            cout << "Not found.";

        cout << "Stop: ";
        cin >> isRunning;
    }

    return 0;


}