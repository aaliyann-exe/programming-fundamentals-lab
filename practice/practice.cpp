#include<iostream>
#include<string>
using namespace std;
int main(){
    string name;
    int age;
    cout<<"Enter your name:";
    cin>>name;
    cout<<"Enter your age:";
    cin>>age;
    cout << "Hello " << name << "!\tyou will turn" << age++ << "\tnext year!";
    return 0;
}