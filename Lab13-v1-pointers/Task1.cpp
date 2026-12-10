#include<iostream>
using namespace std;

int main() {

    int units = 350;
    double rate = 12.5;
    double bill;

    int *unitsPtr = &units;
    double *ratePtr = &rate;
    double *billPtr = &bill;

    *billPtr = *unitsPtr * *ratePtr;

    cout << "Units consumed : " << *unitsPtr << "  (address: " << unitsPtr << ")" << endl;
    cout << "Rate per unit  : " << *ratePtr << "  (address: " << ratePtr << ")" << endl;
    cout << "Bill           : " << *billPtr << "  (address: " << billPtr << ")" << endl;

    *unitsPtr = 400;
    *billPtr = *unitsPtr * *ratePtr;

    cout << "\nAfter correction through pointers:" << endl;
    cout << "Units consumed : " << *unitsPtr << endl;
    cout << "Bill           : " << *billPtr << endl;

    return 0;

}
