/* s105 - small menu program
   a) prints a star triangle
   b) prints the factorial of a number */
#include <iostream>
using namespace std;

void printTriangle(int rows)
{
    for (int r = 1; r <= rows; r++)
    {
        for (int s = 1; s <= rows - r; s++)
            cout << " ";
        for (int st = 1; st <= 2 * r - 1; st++)
            cout << "*";
        cout << endl;
    }
}

long factorial(int value)
{
    long answer = 1;
    while (value > 1)
    {
        answer *= value;
        value--;
    }
    return answer;
}

int main()
{
    char option;
    int x;

    do
    {
        cout << "a) Triangle  b) Factorial  q) Quit : ";
        cin >> option;

        switch (option)
        {
        case 'a':
            printTriangle(5);
            break;
        case 'b':
            cout << "Number: ";
            cin >> x;
            cout << x << "! = " << factorial(x) << endl;
            break;
        case 'q':
            cout << "Bye!" << endl;
            break;
        default:
            cout << "Unknown option" << endl;
        }
    } while (option != 'q');

    return 0;
}
