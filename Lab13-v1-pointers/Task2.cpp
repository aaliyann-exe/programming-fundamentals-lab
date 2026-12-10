#include<iostream>
using namespace std;

const int SIZE = 6;

int main() {

    int marks[SIZE] = {15, 18, 12, 20, 9, 16};
    int *ptr = marks;
    int total = 0;

    for (int i = 0; i < SIZE; i++) {
        cout << "Student " << i + 1 << ": " << *(ptr + i) << "  (address: " << (ptr + i) << ")" << endl;
    }

    for (int i = 0; i < SIZE; i++) {
        if (*(ptr + i) < 10)
            *(ptr + i) += 2;
    }

    cout << "\nUpdated marks: ";
    for (int i = 0; i < SIZE; i++) {
        cout << *(ptr + i) << " ";
        total += *(ptr + i);
    }
    cout << endl;

    cout << "Total   = " << total << endl;
    cout << "Average = " << (double)total / SIZE << endl;

    return 0;

}
