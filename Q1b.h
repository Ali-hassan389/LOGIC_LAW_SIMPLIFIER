#pragma once
#include "Q1a.h"

const int Max_Premises = 10;
const int Max_Variables = 26;
const int Max_Rules = 9;

struct Argument {
    string premises[Max_Premises];
    int premiseCount;
    string conclusion;
};

void inputArgument(Argument& argument);
string removeArgumentSpaces(const string& input);
string convertArgumentExpression(const string& input);

void collectVariables(const Argument& argument, char variables[], int& variableCount);
bool variableExists(const char variables[], int variableCount, char variable);

char truthSymbol(bool value);
void printTruthTableHeader(const Argument& argument, const char variables[], int variableCount);
bool evaluateAllPremises(const Argument& argument, bool values[], bool premiseValues[]);
void printTruthTableRow(const Argument& argument, const char variables[], int variableCount, bool values[], bool premiseValues[], bool conclusionValue, bool critical);
bool testArgument(const Argument& argument, const char variables[], int variableCount, bool counterexample[], bool& hasCounterexample);
void printCounterexample(const char variables[], int variableCount, bool counterexample[]);
void runInferenceTester();

Argument createModusPonens();
Argument createModusTollens();
Argument createHypotheticalSyllogism();
Argument createDisjunctiveSyllogism();
Argument createAddition();
Argument createSimplification();
Argument createConjunction();
Argument createResolution();
Argument createConstructiveDilemma();
