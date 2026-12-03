// Student: s101
// Program: Grade calculator for 5 subjects
#include <iostream>
using namespace std;

int main()
{
    int marks[5];
    int total = 0;
    float average;

    /* take marks of all five subjects
       from the user one by one */
    for (int i = 0; i < 5; i++)
    {
        cout << "Enter marks of subject " << i + 1 << ": ";
        cin >> marks[i];

        // make sure marks are between 0 and 100
        while (marks[i] < 0 || marks[i] > 100)
        {
            cout << "Invalid! Enter marks again: ";
            cin >> marks[i];
        }
        total = total + marks[i];
    }

    average = total / 5.0;

    cout << "Total marks: " << total << endl;
    cout << "Average: " << average << endl;

    // decide the grade using the average
    if (average >= 85)
    {
        cout << "Grade: A" << endl;
    }
    else if (average >= 70)
    {
        cout << "Grade: B" << endl;
    }
    else if (average >= 55)
    {
        cout << "Grade: C" << endl;
    }
    else if (average >= 40)
    {
        cout << "Grade: D" << endl;
    }
    else
    {
        cout << "Grade: F" << endl;
    }

    return 0;
}
