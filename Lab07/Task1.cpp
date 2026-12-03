#include <iostream>
using namespace std;

const int FEE_PER_CREDIT = 15000;
int totalCollected = 0;

int calculateFee(int creditHours) {
    int fee = creditHours * FEE_PER_CREDIT;
    if (creditHours > 18) {
        int lateFine = 5000;
        fee += lateFine;
    }
    return fee;
}

int generateReceiptNo() {
    static int receiptNo = 5000;
    receiptNo++;
    return receiptNo;
}

void collectPayment(int creditHours) {
    int fee = calculateFee(creditHours);
    int receipt = generateReceiptNo();
    totalCollected += fee;
    cout << "Receipt No: " << receipt << " | Fee: " << fee << endl;
}

int main() {
    for (int i = 1; i <= 5; i++) {
        int creditHours;
        cout << "Enter credit hours for student " << i << ": ";
        cin >> creditHours;
        collectPayment(creditHours);
    }

    cout << "\nTotal collected: " << totalCollected << endl;

    return 0;
}
