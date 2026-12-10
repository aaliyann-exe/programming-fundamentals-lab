#include<iostream>
using namespace std;

bool transfer(double *from, double *to, double amount) {

    if (*from < amount)
        return false;

    *from -= amount;
    *to += amount;
    return true;

}

void getStatement(double a, double b, double *total, double *difference) {
    *total = a + b;
    *difference = a - b;
}

void addInterest(double *balance, double percent) {
    *balance += *balance * percent / 100;
}

void showBalances(double a, double b) {
    cout << "Account A: " << a << endl;
    cout << "Account B: " << b << endl;
}

int main() {

    double accA = 5000, accB = 2000;
    double total, difference;

    getStatement(accA, accB, &total, &difference);
    cout << "Total = " << total << ", Difference = " << difference << endl;

    if (transfer(&accA, &accB, 1500))
        cout << "Transfer of 1500 successful." << endl;
    else
        cout << "Transfer of 1500 failed: insufficient balance." << endl;
    showBalances(accA, accB);

    if (transfer(&accA, &accB, 4000))
        cout << "Transfer of 4000 successful." << endl;
    else
        cout << "Transfer of 4000 failed: insufficient balance." << endl;

    addInterest(&accA, 10);
    addInterest(&accB, 10);

    cout << "After 10% interest:" << endl;
    showBalances(accA, accB);

    return 0;

}
