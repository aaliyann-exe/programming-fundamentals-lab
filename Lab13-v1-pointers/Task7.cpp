#include<iostream>
using namespace std;

void inputMarks(double *marks, int n) {
    cout << "Enter marks: ";
    for (int i = 0; i < n; i++)
        cin >> *(marks + i);
}

void displayMarks(const double *marks, int n) {
    cout << "Marks: ";
    for (const double *p = marks; p < marks + n; p++)
        cout << *p << " ";
    cout << endl;
}

double *findHighest(double *marks, int n) {

    double *high = marks;
    for (double *p = marks; p < marks + n; p++) {
        if (*p > *high)
            high = p;
    }
    return high;

}

double *findLowest(double *marks, int n) {

    double *low = marks;
    for (double *p = marks; p < marks + n; p++) {
        if (*p < *low)
            low = p;
    }
    return low;

}

void reverseMarks(double *marks, int n) {

    double *left = marks;
    double *right = marks + n - 1;

    while (left < right) {
        double temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }

    cout << "Reversed order: ";
    for (double *p = marks; p < marks + n; p++)
        cout << *p << " ";
    cout << endl;

}

int main() {

    double *marks = nullptr;
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    marks = new double[n];
    if (marks == nullptr) {
        cout << "Memory allocation failed!" << endl;
        return 1;
    }

    inputMarks(marks, n);
    displayMarks(marks, n);

    double *highPtr = findHighest(marks, n);
    double *lowPtr = findLowest(marks, n);

    cout << "Highest: " << *highPtr << " (Student " << highPtr - marks + 1 << ")" << endl;
    cout << "Lowest : " << *lowPtr << " (Student " << lowPtr - marks + 1 << ")" << endl;

    double sum = 0;
    int passed = 0, failed = 0;

    for (double *p = marks; p < marks + n; p++) {
        sum += *p;
        if (*p >= 50)
            passed++;
        else
            failed++;
    }

    cout << "Average: " << sum / n << endl;
    cout << "Passed: " << passed << ", Failed: " << failed << endl;

    reverseMarks(marks, n);

    if (highPtr == lowPtr)
        cout << "Highest and lowest are the same student." << endl;
    else
        cout << "Highest and lowest are different students." << endl;

    delete[] marks;
    marks = nullptr;

    return 0;

}
