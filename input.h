#ifndef INPUT_H
#define INPUT_H
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Positive numbers only
inline double getpinput(string prompt)
{
    double num;
    while (true)
    {
        cout << prompt;
        if (cin >> num && num > 0)
            return num;
        cout << "Input a number greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Any number
inline double getinput(string prompt)
{
    double num;
    while (true)
    {
        cout << prompt;
        if (cin >> num)
            return num;
        cout << "Invalid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
#endif