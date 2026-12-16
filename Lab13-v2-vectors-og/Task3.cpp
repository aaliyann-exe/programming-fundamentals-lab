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

void showHistory(const vector<string> &history) {

    if (history.empty()) {
        cout << "No history." << endl;
        return;
    }

    for (int i = 0; i < history.size(); i++)
        cout << i + 1 << ". " << history[i] << endl;
    cout << "Total pages: " << history.size() << endl;

}

int main() {

    vector<string> history;
    string page;
    int choice;

    do {

        cout << "\n1 Visit page, 2 Back, 3 Current page, 4 Show history, 5 Exit" << endl;
        cout << "Enter choice: ";
        choice = readNumber();

        switch (choice) {
            case 1:
                cout << "Enter page name: ";
                getline(cin >> ws, page);
                history.push_back(page);
                cout << "Visited: " << history.back() << endl;
                break;
            case 2:
                if (history.empty()) {
                    cout << "No history." << endl;
                }
                else {
                    cout << "Left page: " << history.back() << endl;
                    history.pop_back();
                }
                break;
            case 3:
                if (history.empty())
                    cout << "No page open." << endl;
                else
                    cout << "Current page: " << history.back() << endl;
                break;
            case 4:
                showHistory(history);
                break;
            case 5:
                cout << "Browser closed." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);

    return 0;

}
