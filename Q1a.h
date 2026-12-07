#pragma once
#include <iostream>
#include <string>
using namespace std;
// Custom symbols for my code
const char NOT = '!';   // this is for negation (¬)
const char AND = '&';   // this is conjunction (∧)
const char OR = '|';    // this is disjunction (∨)
const char IMP = '>';   // this is implication (→)
const char IFF = '=';   // this is biconditional (↔)

// since unicodes are all not 1 byte we need to convert them into our used symbols too or else they would be read as ? Question Mark
const string NOT_u = "\xC2\xAC";  // ¬
const string AND_u = "\xE2\x88\xA7";  // ∧
const string OR_u = "\xE2\x88\xA8";  // ∨
const string IMP_u = "\xE2\x86\x92";  // →
const string IFF_u = "\xE2\x86\x94";  // ↔

string removeSpaces(string input); 
bool isOperator(char c);
bool isBinary(char c);

int match(string input, int start);
int precedence(char c);

string addBrackets(string s);
bool splitExpression(string s, char& op, string& L, string& R);

bool isComp(string a, string b);
string flipNeg(string s);

bool hasOpChild(string target, char op, string sub);

string Replace(string input, string f, string w);
string convert(string s);


bool isLetter(char c); 
bool isDigit(char c);
bool isOperand(char c);
bool balancedBrackets(string s);

bool validation(string s);

int countTokens(string s);
int countVariables(string s);

bool checkLimits(string s);

bool lawBiconditional(string s, string& r);
bool lawContrapositive(string s, string& r);
bool lawConditional(string s, string& r);
bool lawDoubleNegation(string s, string& r);
bool lawDeMorgan(string s, string& r);
bool lawNegation(string s, string& r);
bool lawDomination(string s, string& r);
bool lawIdentity(string s, string& r);
bool lawIdempotent(string s, string& r);
bool lawAbsorption(string s, string& r);
bool lawDistributive(string s, string& r);
bool lawAssociative(string s, string& r);
bool lawCommutative(string s, string& r);


string lawName(int no);

bool tryLaw(int no, string s, string& r);

bool applyFirst(int no, string s, string& result);

int simplifyAll(string start, string steps[], string names[], int maxSteps);

bool eval(string s, bool val[]);

bool checkEquivalent(string a, string b);

string toDisplay(string s, bool unicode);
string showEq(string s, bool unicode);
void runSimplifier(string entered, string t);
