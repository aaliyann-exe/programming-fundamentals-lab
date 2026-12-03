#include<iostream>
using namespace std;

const int DAYS = 7;

int main() {

    int arr[DAYS] = {31, 34, 29, 36, 33, 38, 30};
    int *p = arr;
    int *hotPtr = arr;
    int *coldPtr = arr;
    int sum = 0;

    for (int i = 0; i < DAYS; i++) {
        if (*p > *hotPtr)
            hotPtr = p;
        if (*p < *coldPtr)
            coldPtr = p;
        sum += *p;
        p++;
    }

    int hotDay = hotPtr - arr + 1;
    int coldDay = coldPtr - arr + 1;
    int gap = hotPtr - coldPtr;

    if (gap < 0)
        gap = -gap;

    cout << "Hottest : " << *hotPtr << " (Day " << hotDay << ")" << endl;
    cout << "Coldest : " << *coldPtr << " (Day " << coldDay << ")" << endl;
    cout << "Days between them: " << gap << endl;
    cout << "Average temperature: " << (double)sum / DAYS << endl;

    cout << "Reverse order: ";
    p = arr + DAYS - 1;
    for (int i = 0; i < DAYS; i++) {
        cout << *p << " ";
        p--;
    }
    cout << endl;

    return 0;

}
