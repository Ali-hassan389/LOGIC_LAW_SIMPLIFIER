#include "Q1b.h"
using namespace std;
string removeArgumentSpaces(const string& input) {
    string result;
    for (int i = 0; i < input.length(); i++)
    {
        if (input[i] != ' ' && input[i] != '\t')
        {
            result += input[i];
        }
    }
    return result;
}
string convertArgumentExpression(const string& input) {
    string s = input;
    s = removeArgumentSpaces(s);
    s = Replace(s, "<->", "=");
    s = Replace(s, "->", ">");
    s = Replace(s, "~", "!");
    s = Replace(s, NOT_u, "!");
    s = Replace(s, AND_u, "&");
    s = Replace(s, OR_u, "|");
    s = Replace(s, IMP_u, ">");
    s = Replace(s, IFF_u, "=");
    return s;
}

bool variableExists(const char variables[], int count, char variable) {
    for (int i = 0; i < count; i++)
        if (variables[i] == variable)
            return true;

    return false;
}
void collectVariables(const Argument& argument, char variables[], int& variableCount) {
    variableCount = 0;
    for (int i = 0; i < argument.premiseCount; i++)
    {
        for (int j = 0; j < argument.premises[i].length(); j++)
        {
            char current = argument.premises[i][j];
            if (current >= 'a' && current <= 'z')
            {
                if (!variableExists(variables, variableCount, current))
                {
                    variables[variableCount] = current;
                    variableCount++;
                }
            }
        }
    }
    for (int i = 0; i < argument.conclusion.length(); i++)
    {
        char current = argument.conclusion[i];
        if (current >= 'a' && current <= 'z')
        {
            if (!variableExists(variables, variableCount, current))
            {
                variables[variableCount] = current;
                variableCount++;
            }
        }
    }
    for (int i = 0; i < variableCount - 1; i++)
    {
        for (int j = i + 1; j < variableCount; j++)
        {
            if (variables[i] > variables[j])
            {
                char temporary = variables[i];
                variables[i] = variables[j];
                variables[j] = temporary;
            }
        }
    }
}
void inputArgument(Argument& argument) {
    argument.premiseCount = 0;
    argument.conclusion = "";
    int numberOfPremises;
    cout << "Enter number of premises: ";
    cin >> numberOfPremises;
    cin.ignore();
    if (numberOfPremises <= 0 || numberOfPremises > Max_Premises)
    {
        cout << "Invalid number of premises." << endl;
        return;
    }
    argument.premiseCount = numberOfPremises;
    for (int i = 0; i < argument.premiseCount; i++)
    {
        string enteredPremise;
        cout << "Enter premise " << i + 1 << ": ";
        getline(cin, enteredPremise);
        argument.premises[i] = convertArgumentExpression(enteredPremise);
    }
    string enteredConclusion;
    cout << "Enter conclusion: ";
    getline(cin, enteredConclusion);
    argument.conclusion = convertArgumentExpression(enteredConclusion);
}

char truthSymbol(bool value) {
    return value ? 'T' : 'F';
}

void printTruthTableHeader(const Argument& argument, const char variables[], int variableCount) {
    for (int i = 0; i < variableCount; i++) cout << variables[i] << "\t";
    for (int i = 0; i < argument.premiseCount; i++) cout << "P" << i + 1 << "\t";
    cout << "Conclusion\tCritical" << endl;
    cout << "--------------------------------------------------" << endl;
}

bool evaluateAllPremises(const Argument& argument, bool values[], bool premiseValues[]) {
    bool allTrue = true;
    for (int i = 0; i < argument.premiseCount; i++) {
        premiseValues[i] = eval(addBrackets(argument.premises[i]), values);
        if (!premiseValues[i]) allTrue = false;
    }
    return allTrue;
}

void printTruthTableRow(const Argument& argument,const char variables[],int variableCount,bool values[],bool premiseValues[],bool conclusionValue,bool critical) {
    for (int i = 0; i < variableCount; i++)
    {
        cout << truthSymbol(values[variables[i] - 'a']) << "\t";
    }
    for (int i = 0; i < argument.premiseCount; i++)
    {
        cout << truthSymbol(premiseValues[i]) << "\t";
    }
    cout << truthSymbol(conclusionValue) << "\t\t";
    if (critical)
    {
        cout << "Yes";
    }
    else
    {
        cout << "No";
    }
    cout << endl;
}
bool testArgument(const Argument& argument,const char variables[],int variableCount,bool counterexample[],bool& hasCounterexample) {
    hasCounterexample = false;
    bool values[Max_Variables] = {};
    bool premiseValues[Max_Premises] = {};
    printTruthTableHeader(argument, variables, variableCount);
    int totalRows = 1 << variableCount;
    bool argumentIsValid = true;
    for (int mask = 0; mask < totalRows; mask++)
    {
        for (int i = 0; i < variableCount; i++)
        {
            bool currentValue = ((mask >> i) & 1);
            values[variables[i] - 'a'] = currentValue;
        }
        bool allPremisesTrue =evaluateAllPremises(argument, values, premiseValues);
        bool conclusionValue =eval(addBrackets(argument.conclusion), values);
        bool critical = allPremisesTrue;

        printTruthTableRow(argument,variables,variableCount,values,premiseValues,conclusionValue,critical);
        if (allPremisesTrue && !conclusionValue)
        {
            argumentIsValid = false;
            hasCounterexample = true;
            for (int i = 0; i < Max_Variables; i++)
            {
                counterexample[i] = values[i];
            }
        }
    }
    return argumentIsValid;
}

void printCounterexample(const char variables[], int variableCount, bool counterexample[]) {
    cout << "\nCounterexample row:" << endl;
    for (int i = 0; i < variableCount; i++)
        cout << variables[i] << " = " << truthSymbol(counterexample[variables[i] - 'a']) << endl;
}
void runPreparedArgument(Argument argument, string name) {
    cout << "\nTesting: " << name << "\n----------------------------------------\n";
    char variables[Max_Variables];
    int count;
    collectVariables(argument, variables, count);
    bool counterexample[Max_Variables] = {};
    bool hasCounterexample;
    bool valid = testArgument(argument, variables, count, counterexample, hasCounterexample);
    cout << "\n" << (valid ? "Valid" : "False") << endl;
    if (!valid && hasCounterexample)
        printCounterexample(variables, count, counterexample);
}

void runInferenceTester() {
    int choice;
    do {
        cout << "\n===== Rules of Inference =====\n"
            << "1. Modus Ponens\n2. Modus Tollens\n"
            << "3. Hypothetical Syllogism\n4. Disjunctive Syllogism\n"
            << "5. Addition\n6. Simplification\n7. Conjunction\n"
            << "8. Resolution\n9. Constructive Dilemma\n"
            << "10. Enter a custom argument\n0. Return\n"
            << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        Argument argument;
        string name;
        switch (choice) {
        case 1: argument = createModusPonens(); name = "Modus Ponens"; break;
        case 2: argument = createModusTollens(); name = "Modus Tollens"; break;
        case 3: argument = createHypotheticalSyllogism(); name = "Hypothetical Syllogism"; break;
        case 4: argument = createDisjunctiveSyllogism(); name = "Disjunctive Syllogism"; break;
        case 5: argument = createAddition(); name = "Addition"; break;
        case 6: argument = createSimplification(); name = "Simplification"; break;
        case 7: argument = createConjunction(); name = "Conjunction"; break;
        case 8: argument = createResolution(); name = "Resolution"; break;
        case 9: argument = createConstructiveDilemma(); name = "Constructive Dilemma"; break;
        case 10:
            inputArgument(argument);
            if (argument.premiseCount > 0) runPreparedArgument(argument, "Custom Argument");
            continue;
        case 0:
            cout << "Returning..." << endl;
            continue;
        default:
            cout << "Invalid choice." << endl;
            continue;
        }
        runPreparedArgument(argument, name);
    } while (choice != 0);
}

Argument makeArgument(const string premises[], int count, const string& conclusion) {
    Argument argument;
    argument.premiseCount = count;
    for (int i = 0; i < count; i++) argument.premises[i] = premises[i];
    argument.conclusion = conclusion;
    return argument;
}
Argument createModusPonens() {
    const string p[] = { "p>q", "p" };
    return makeArgument(p, 2, "q");
}
Argument createModusTollens() {
    const string p[] = { "p>q", "!q" };
    return makeArgument(p, 2, "!p");
}
Argument createHypotheticalSyllogism() {
    const string p[] = { "p>q", "q>r" };
    return makeArgument(p, 2, "p>r");
}
Argument createDisjunctiveSyllogism() {
    const string p[] = { "p|q", "!p" };
    return makeArgument(p, 2, "q");
}
Argument createAddition() {
    const string p[] = { "p" };
    return makeArgument(p, 1, "p|q");
}
Argument createSimplification() {
    const string p[] = { "p&q" };
    return makeArgument(p, 1, "p");
}
Argument createConjunction() {
    const string p[] = { "p", "q" };
    return makeArgument(p, 2, "p&q");
}
Argument createResolution() {
    const string p[] = { "p|q", "!p|r" };
    return makeArgument(p, 2, "q|r");
}
Argument createConstructiveDilemma() {
    const string p[] = { "(p>q)&(r>s)", "p|r" };
    return makeArgument(p, 2, "q|s");
}
