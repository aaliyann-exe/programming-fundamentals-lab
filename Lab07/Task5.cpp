//Aaliyan Amjad Reg#2603005
#include <iostream>
using namespace std;

void countdown(int n) {
    if (n == 0) {
        cout << "Library closed!" << endl;
        return;
    }
    cout << n << " minutes left" << endl;
    countdown(n - 1);
}

int totalBooks(int n) {
    if (n == 1)
        return 1;
    return n + totalBooks(n - 1);
}

int factorial(int n) {
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

int main() {

    int n;
    cout << "Enter a number: ";
    cin >> n;

    countdown(n);
    cout << "Total books after " << n << " days = " << totalBooks(n) << endl;
    cout << "Ways to place " << n << " books on a shelf = " << factorial(n) << endl;

    return 0;

}
