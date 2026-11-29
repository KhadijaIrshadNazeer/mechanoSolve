#ifndef QUOTE_H
#define QUOTE_H
#include <iostream>
#include <string>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
using namespace std;

const int QUOTE_COUNT = 12;

const string quotes[QUOTE_COUNT] = {
    "If I have seen further, it is by standing on the shoulders of giants. - Isaac Newton",
    "Imagination is more important than knowledge. - Albert Einstein",
    "The important thing is not to stop questioning. - Albert Einstein",
    "The first principle is that you must not fool yourself. - Richard Feynman",
    "Nature is pleased with simplicity. - Isaac Newton",
    "Draw the diagram first. Half the problem solves itself.",
    "Units never lie. Check them every time.",
    "Every force has a story. Let's solve it step by step.",
    "Mass, motion, and a little patience.",
    "Equations are just sentences about the universe.",
    "Slow down and check your signs. Direction matters.",
    "Plug in the numbers, trust the process."
};

inline void showwelcomequote() {
    int index = rand() % QUOTE_COUNT;
    cout << "\n\"" << quotes[index] << "\"\n";
}
#endif