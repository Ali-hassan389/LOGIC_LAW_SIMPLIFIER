#include "Q1a.h"
#include <cstdlib>

int main() {
    system("chcp 65001 > nul");
    cout << "\nAbdur Rehman and Ali's Logic Law Simplifier\n";
    string equation;
    cout << "Enter equation: ";
    getline(cin, equation);
    string clean = removeSpaces(convert(equation));
    if (validation(clean) && checkLimits(clean)) 
        runSimplifier(equation, clean);
    else cout << "Invalid expression.\n";
    system("pause>0");
    return 0;
}
