#include<iostream>
#include<string>
using namespace std;

int countWords(string str) {

    int count = 0;
    bool inWord = false;

    for (int i = 0; i < str.length(); i++) {

        if (str[i] != ' ' && str[i] != '\t') {
            if (!inWord) {
                count++;
                inWord = true;
            }
        } else {
            inWord = false;
        }

    }
    return count;
}

bool isPalindrome(string str) {

    int start = 0;
    int end = str.length() - 1;

    while (start < end) {
        if (tolower(str[start]) != tolower(str[end]))
            return false;
        start++;
        end--;
    }

    return true;

}

string toLowerCase(string str) {

    for (int i = 0; i < str.length(); i++)
        str[i] = tolower(str[i]);

    return str;

}

string toUpperCase(string str) {

    for (int i = 0; i < str.length(); i++)
        str[i] = toupper(str[i]);

    return str;
    
}

int findWord(string str, string word) {

    int len = str.length();
    int wordLen = word.length();

    if (wordLen == 0)
        return -1;

    for (int i = 0; i <= len - wordLen; i++) {
        int j = 0;
        while (j < wordLen && str[i + j] == word[j])
            j++;
        if (j == wordLen)
            return i;
    }

    return -1;

}

int main() {

    string str, word;
    int choice;

    cout << "Enter a string: ";
    getline(cin, str);

    do {
        cout << endl << "===== String Menu =====" << endl;
        cout << "1. Length of string" << endl;
        cout << "2. Count words" << endl;
        cout << "3. Check palindrome" << endl;
        cout << "4. Find a word" << endl;
        cout << "5. Convert to lowercase" << endl;
        cout << "6. Convert to uppercase" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Length: " << str.length() << endl;
                break;
            case 2:
                cout << "Number of words: " << countWords(str) << endl;
                break;
            case 3:
                if (isPalindrome(str))
                    cout << "\"" << str << "\" is a palindrome." << endl;
                else
                    cout << "\"" << str << "\" is not a palindrome." << endl;
                break;
            case 4: {
                cin.ignore();
                cout << "Enter word to find: ";
                getline(cin, word);
                int pos = findWord(str, word);
                if (pos != -1)
                    cout << "Word found at position " << pos << " (index starting from 0)." << endl;
                else
                    cout << "Word not found." << endl;
                break;
            }
            case 5:
                str = toLowerCase(str);
                cout << "Lowercase: " << str << endl;
                break;
            case 6:
                str = toUpperCase(str);
                cout << "Uppercase: " << str << endl;
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 0);

    return 0;

}
