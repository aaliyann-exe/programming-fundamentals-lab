// s103 - find the largest, smallest and sum of a list of numbers
#include <iostream>
using namespace std;

int main()
{
    const int SIZE = 10;
    int numbers[SIZE];
    int count;

    cout << "How many numbers (1-10)? ";
    cin >> count;
    while (count < 1 || count > SIZE)
    {
        cout << "Please enter between 1 and 10: ";
        cin >> count;
    }

    // read all the numbers into the array
    for (int i = 0; i < count; i++)
    {
        cout << "Number " << i + 1 << ": ";
        cin >> numbers[i];
    }

    int largest = numbers[0];
    int smallest = numbers[0];
    int sum = 0;

    for (int i = 0; i < count; i++)
    {
        if (numbers[i] > largest)
            largest = numbers[i];
        if (numbers[i] < smallest)
            smallest = numbers[i];
        sum += numbers[i];
    }

    cout << "Largest: " << largest << endl;
    cout << "Smallest: " << smallest << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << (double)sum / count << endl;

    return 0;
}
