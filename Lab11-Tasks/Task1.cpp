#include<iostream>
using namespace std;

const double CURRENCY_RATE = 130.0;

double inputPKR() {
    double pkr;
    cout << "Enter amount in PKR: ";
    cin >> pkr;
    return pkr;
}

double toUSD(double pkr) {
    return pkr / CURRENCY_RATE;
}

void outputUSD(double pkr, double usd) {
    cout << pkr << " PKR = " << usd << " USD" << endl;
}

int main() {

    double pkr = inputPKR();
    double usd = toUSD(pkr);
    outputUSD(pkr, usd);
    return 0; 

}
