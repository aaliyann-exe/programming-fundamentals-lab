#include<iostream>
using namespace std;

const int SIZE = 8;

void checkShelf(const int *shelf, int size) {

    if (shelf == nullptr) {
        cout << "Error: shelf does not exist!" << endl;
        return;
    }

    const int *left = shelf;
    const int *right = shelf + size - 1;
    int mismatches = 0;

    while (left < right) {
        if (*left != *right)
            mismatches++;
        left++;
        right--;
    }

    if (mismatches == 0) {
        cout << "Mirrored arrangement (0 mismatches)" << endl;
        return;
    }

    cout << "Not mirrored (" << mismatches << " mismatch";
    if (mismatches > 1)
        cout << "es";
    cout << ")" << endl;

    left = shelf;
    right = shelf + size - 1;

    while (left < right) {
        if (*left != *right) {
            cout << "  Mismatch at positions " << left - shelf + 1 << " and " << right - shelf + 1;
            cout << ": " << *left << " vs " << *right << endl;
        }
        left++;
        right--;
    }

}

int main() {

    int shelf1[SIZE] = {101, 205, 330, 412, 412, 330, 205, 101};
    int shelf2[SIZE] = {101, 205, 330, 412, 415, 330, 205, 101};
    int *shelf3 = nullptr;

    cout << "Shelf 1: ";
    checkShelf(shelf1, SIZE);

    cout << "Shelf 2: ";
    checkShelf(shelf2, SIZE);

    cout << "Shelf 3: ";
    checkShelf(shelf3, SIZE);

    return 0;

}
