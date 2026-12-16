#include<iostream>
#include<string>
#include<vector>
using namespace std;

int readNumber() {

    int value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, enter a number: ";
    }
    return value;

}

void addItem(vector<string> &list) {

    string item;
    cout << "Enter item name: ";
    getline(cin >> ws, item);
    list.push_back(item);
    cout << item << " added." << endl;

}

void removeLast(vector<string> &list) {

    if (list.empty()) {
        cout << "List is empty." << endl;
        return;
    }

    cout << list.back() << " removed." << endl;
    list.pop_back();

}

void updateItem(vector<string> &list) {

    if (list.empty()) {
        cout << "List is empty." << endl;
        return;
    }

    cout << "Enter item number: ";
    int number = readNumber();

    if (number < 1 || number > list.size()) {
        cout << "Invalid item number!" << endl;
        return;
    }

    cout << "Enter new name: ";
    getline(cin >> ws, list.at(number - 1));
    cout << "Item " << number << " updated to " << list.at(number - 1) << "." << endl;

}

void viewList(const vector<string> &list) {

    if (list.empty()) {
        cout << "List is empty." << endl;
        return;
    }

    for (int i = 0; i < list.size(); i++)
        cout << i + 1 << ". " << list[i] << endl;

}

void searchItem(const vector<string> &list) {

    string key;
    cout << "Enter item to search: ";
    getline(cin >> ws, key);

    for (int i = 0; i < list.size(); i++) {
        if (list[i] == key) {
            cout << key << " found at position " << i + 1 << endl;
            return;
        }
    }
    cout << "Not in list." << endl;

}

int main() {

    vector<string> list;
    int choice;

    do {

        cout << "\n1 Add, 2 Remove last, 3 Update, 4 View, 5 Search, 6 Count, 7 Exit" << endl;
        cout << "Enter choice: ";
        choice = readNumber();

        switch (choice) {
            case 1:
                addItem(list);
                break;
            case 2:
                removeLast(list);
                break;
            case 3:
                updateItem(list);
                break;
            case 4:
                viewList(list);
                break;
            case 5:
                searchItem(list);
                break;
            case 6:
                cout << "Total items: " << list.size() << endl;
                break;
            case 7:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 7);

    return 0;

}
