#include <iostream>
#include <cstdlib>
#include <ctime>
#include "banner.h"
#include "quote.h"
#include "input.h"
#include "conversion.h"
#include "cheatsheet.h"
#include "solver.h"
using namespace std;

int main()
{
    srand((unsigned)time(0));   // different quote each run

    showbanner();
    cout << "\n";
    showwelcomequote();
    cout << "\n";

    int choice;
    do
    {
        cout << "\n________Welcome to mechanoSolve______\n";
        cout << "\nHow can mechanoSolve help you?\n\nSelect:";
        cout << "\n1.Numerical Solver (solution along steps)"
             << "\n2.Cheatsheet"
             << "\n3.Unit Converter"
             << "\n4.Exit";
        cout << "\nEnter your selection:";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;   // invalid, falls to default
        }

        switch (choice)
        {
            case 1: numericalSolver(); break;
            case 2: cheatsheet();      break;
            case 3: unitConverter();   break;
            case 4: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid selection. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}