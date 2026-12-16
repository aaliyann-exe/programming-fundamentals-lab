#include<iostream>
#include<vector>
using namespace std;

double readNumber() {

    double value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, enter a number: ";
    }
    return value;

}

int main() {

    vector<double> prices;
    double price;
    double bill = 0;

    cout << "Enter item prices (0 to finish): ";
    price = readNumber();

    while (price != 0) {
        if (price < 0)
            cout << "Invalid price, ignored." << endl;
        else
            prices.push_back(price);
        price = readNumber();
    }

    if (prices.empty()) {
        cout << "No items ordered." << endl;
        return 0;
    }

    cout << "--- Order Summary ---" << endl;
    for (int i = 0; i < prices.size(); i++) {
        cout << "Item " << i + 1 << ": Rs. " << prices[i] << endl;
        bill += prices[i];
    }

    cout << "Total items: " << prices.size() << endl;
    cout << "Bill: Rs. " << bill << endl;

    if (bill > 1000) {
        double discount = bill * 0.10;
        cout << "Discount (10%): Rs. " << discount << endl;
        cout << "Payable: Rs. " << bill - discount << endl;
    }

    return 0;

}
