#include<iostream>
using namespace std;

int main() {

    int n;
    cout << "Enter number of items: ";
    cin >> n;

    double *prices = new double[n];
    double total = 0;

    for (int i = 0; i < n; i++) {
        cout << "Enter price of item " << i + 1 << ": ";
        cin >> *(prices + i);
        total += *(prices + i);
    }

    double *maxPtr = prices;
    for (double *p = prices; p < prices + n; p++) {
        if (*p > *maxPtr)
            maxPtr = p;
    }

    cout << "Total bill: " << total << endl;
    cout << "Most expensive item: " << *maxPtr << " (Item " << maxPtr - prices + 1 << ")" << endl;

    if (total > 5000) {
        cout << "Total exceeds 5000. 10% discount applied." << endl;
        total = 0;
        cout << "Discounted prices: ";
        for (double *p = prices; p < prices + n; p++) {
            *p = *p * 0.9;
            cout << *p << " ";
            total += *p;
        }
        cout << endl;
        cout << "New total: " << total << endl;
    }

    delete[] prices;
    prices = nullptr;

    return 0;

}
