// s104 - reads a list, finds the biggest value, counts evens/odds
//        and searches for a value
#include <iostream>
using namespace std;

int main()
{
    const int MAX = 10;
    int list[MAX];
    int n;

    cout << "How many values (1-10)? ";
    cin >> n;
    while (n < 1 || n > MAX)
    {
        cout << "Please enter between 1 and 10: ";
        cin >> n;
    }

    for (int j = 0; j < n; j++)
    {
        cout << "Value " << j + 1 << ": ";
        cin >> list[j];
    }

    int biggest = list[0];
    for (int j = 0; j < n; j++)
    {
        if (list[j] > biggest)
            biggest = list[j];
    }
    cout << "Biggest value: " << biggest << endl;

    // count even and odd numbers
    int evens = 0;
    int odds = 0;
    for (int j = 0; j < n; j++)
    {
        if (list[j] % 2 == 0)
            evens++;
        else
            odds++;
    }
    cout << "Even count: " << evens << endl;
    cout << "Odd count: " << odds << endl;

    // linear search for a value
    int target;
    bool found = false;
    int position = 0;
    cout << "Enter a value to search: ";
    cin >> target;
    while (position < n && !found)
    {
        if (list[position] == target)
            found = true;
        else
            position++;
    }

    if (found)
        cout << "Found at position " << position + 1 << endl;
    else
        cout << "Not found." << endl;

    return 0;
}
