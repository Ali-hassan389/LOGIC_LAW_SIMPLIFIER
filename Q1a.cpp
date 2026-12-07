#include "Q1a.h"
bool isOperator(char c) {
    return c == AND || c == OR || c == NOT || c == IMP || c == IFF;
}
bool isBinary(char c) {
    return c == AND || c == OR || c == IMP || c == IFF;
}

string removeSpaces(string input) { 
    string t = ""; 
    for (int i = 0; i < input.size(); i++) { 
        if (input[i] != ' ' && input[i] != '\t') 
            t += input[i]; 
    }
    return t;
}

int match(string input, int start) {
    int deep = 0;
    for (int i = start; i < input.size(); i++) {
        if (input[i] == '(')
            deep++;
        if (input[i] == ')')
            deep--;
        if (deep == 0)
            return i;
    }
    return -1;
}

int precedence(char c) { 
    if (c == IFF) { 
        return 1; 
    }
    if (c == IMP) {
        return 2;
    }
    if (c == OR) {
        return 3; 
    } 
    return 4; 
} 

string addBrackets(string s) { 
    while (s.size() >= 2 && s[0] == '(' && match(s, 0) == s.size() - 1) { 
        s = s.substr(1, s.size() - 2); 
    } 
    int deep = 0, operatorindex = -1, minPrecedence = 100; 
    for (int i = 0; i < s.size(); ++i) { 
        char c = s[i]; 
        if (c == '(') 
            deep++;
        else if (c == ')') 
            deep--; 
        else if (deep == 0 && isBinary(c)) { 
            int p = precedence(c);
            if (p < minPrecedence || (p == minPrecedence && c != IMP)) { 
                minPrecedence = p; 
                operatorindex = i;
            } 
        }
    } 

    // Base case is negation or single variable
    if (operatorindex == -1) { 
        if (!s.empty() && s[0] == NOT) 
            return "!" + addBrackets(s.substr(1)); 
        return s;
    }
    // use recursion to put brackets on left substring operand
    string left = addBrackets(s.substr(0, operatorindex)); 
    // use recursion to put brackets on right substring operand
    string right = addBrackets(s.substr(operatorindex + 1)); 
    // Combine into string form (L op R)
    return "(" + left + s[operatorindex] + right + ")";
} 
bool splitExpression(string s, char& op, string& L, string& R) {
    if (s.size() < 3 || s[0] != '(') 
        return false; 
    int deep = 0; 
    for (int i = 1; i < s.size() - 1; ++i) { 
        if (s[i] == '(')
            deep++; 
        else if (s[i] == ')') 
            deep--;
        else if (deep == 0 && isBinary(s[i])) { 
            op = s[i];
            L = s.substr(1, i - 1); 
            R = s.substr(i + 1, s.size() - i - 2); 
            return true; 
        } 
    }
    return false; 
} 

bool isComp(string a, string b) { 
    return (a == "!" + b) || (b == "!" + a); 
} 
string flipNeg(string s) {
    return !s.empty() && s[0] == NOT ? s.substr(1) : "!" + s;
}

bool hasOpChild(string target, char op, string sub) { 
    char curOp;
    string L, R;
    if (!splitExpression(target, curOp, L, R)) 
        return false;
    return (curOp == op) && (L == sub || R == sub); 
}

string Replace(string input, string f, string w) {
	int position = input.find(f);
	while (position != string::npos) {
		input.replace(position, f.size(), w);
		position = input.find(f, position + w.size());
	}
	return input;

}
string convert(string s) {
    s = Replace(s, "<->", "=");
    s = Replace(s, "->", ">");
    s = Replace(s, IFF_u, "=");
    s = Replace(s, IMP_u, ">");
    s = Replace(s, NOT_u, "!");
    s = Replace(s, AND_u, "&");
    s = Replace(s, OR_u, "|");
    return s;
}

bool isLetter(char c) {
    return islower(c) || isupper(c);
}
bool isDigit(char c) {
    return c >= '0' && c <= '9';
}
bool isOperand(char c) {
    return (c >= 'a' && c <= 'z') || c == 'T' || c == 'F';
}
bool balancedBrackets(string s) {
	char stack[200];
	int top = -1;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == '(') {
			if (top == 199) {
				cout << " Too many opening brackets used Invalid" << endl;
				return false;
			}
			top++;
			stack[top] = '(';
		}
		else if (s[i] == ')') {
			if (top == -1) {
				cout << "Unbalanced brackets found " << endl;
				return false;
			}
			top--;
		}
	}
	if (top != -1) {
		cout << "Unbalanced brackets found " << endl;
		return false;
	}
	return true;
}

bool validation(string s) {
	// first check is if 1 variable is written as 2 characters e.g pq
	for (int i = 0; i < s.size(); i++) {
		if (isLetter(s[i])) {
			int j = i;
			while (j < s.size() && (isLetter(s[j]) || isDigit(s[j]))) {
				j++;
			}
			if (j - i > 1) {
				cout << " Variable is Rejected it is longer than 1 character " << endl;
				return false;
			}
		}
	}
	// second check is only allowed characters and symbols to be used
	for (int i = 0; i < s.size(); i++) {
		char c = s[i];
		bool OK = isOperand(c) || isOperator(c) || c == NOT || c == '(' || c == ')' || c == ' ' || c == '\t';
		if (OK == false) {
			if ((unsigned char)c >= 128) {
				cout << " non ASCII symbol used Invalid " << endl;
			}
			else if (isLetter(c)) {
				cout << " variables must be lowercase and T and F are constants" << endl;
			}
			else
				cout << " use only known symbols unknown symbol used" << endl;
			return false;
		}
	}
	// third check is to remove spaces between neighbours
	string t = removeSpaces(s); 
	if (t.size() == 0) {
		cout << " Empty Equation detected " << endl;
		return false;
	}
	// fourth check is bracket balancing
	if (balancedBrackets(t) == false) {
		return false;
	}
	// final check if operator is present with operands or not
	for (int i = 0; i < t.size(); i++) {
		char c = t[i];
		char previous;
		bool isprevousOperand;
		if (i == 0) {
			previous = '\0';
		}
		else {
			previous = t[i - 1];
		}
		isprevousOperand = isOperand(previous) || previous == ')';

		if (isOperand(c) || c == NOT || c == '(') {
			if (isprevousOperand) {
				cout << "Missing operator between two operators " << endl;
				return false;
			}
		}
		else if (isOperator(c)) {
			if (isprevousOperand == false) {
				cout << " Two operators in a row or missing operator or equation starting with opeartor" << endl;
				return false;
			}
		}
		else {
			if (isprevousOperand == false) {
				cout << "Missing end operand or empty brackets " << endl;
				return false;
			}
		}
	}
	char last = t[t.size() - 1];
	if (!(isOperand(last) || last == ')')) {
		cout << " Equation ends with a operator " << endl;
		return false;
	}
	return true;
}
int countTokens(string s) {
	int count = 0;
	for (int i = 0; i < s.size(); i++) {
		if (isOperand(s[i]) || isOperator(s[i])) {
			count++;
		}
	}
	return count;
}
int countVariables(string s) {
	bool seen[26] = { false };
	int count = 0;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] >= 'a' && s[i] <= 'z') {
			int k = s[i] - 'a';
			if (seen[k] == false) {
				seen[k] = true;
				count++;
			}
		}
	}
	return count;
}
bool checkLimits(string s) {
	int tokens = countTokens(s);
	if (tokens < 10) {
		cout << " Equation has less tokens Minimum 10 needed" << endl;
		return false;
	}
	if (tokens > 20) {
		cout << " Equation has more tokens Maximum 20 needed" << endl;
		return false;
	}
	if (countVariables(s) > 4) {
		cout << " Equation has more than 4 variables" << endl;
		return false;
	}
	return true;
}

bool lawBiconditional(string s, string& r) {
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R) || op != IFF) 
        return false;
    r = "((" + L + ">" + R + ")&(" + R + ">" + L + "))";
    return true;
}
// Law 13: (p->q) == ~q->~p
bool lawContrapositive(string s, string& r) {
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR)) 
        return false;
    char o1, o2; 
    string a, b, c, d;
    if (!splitExpression(L, o1, a, b) || o1 != IMP)
        return false;
    if (!splitExpression(R, o2, c, d) || o2 != IMP) 
        return false;
    if (L == R) return false;                       
    if (c == flipNeg(b) && d == flipNeg(a)) {
        r = "(" + L + op + L + ")";
        return true;
    }
    return false;
}
// Law 11: (A->B) == ~A  ∨ B
bool lawConditional(string s, string& r) {
    char op;
    string L, R;
    if (!splitExpression(s, op, L, R) || op != IMP)
        return false;
    r = "(!" + L + "|" + R + ")";
    return true;
}
// Law 4: ~~A = A
bool lawDoubleNegation(string s, string& r) {
    if (s.size() >= 3 && s[0] == NOT && s[1] == NOT) {
        r = s.substr(2);
    return true; 
    }
    return false;
}
// Law 9: ~(A ∨ B) == ~A ∧ ~B  or  ~(A ∧ B) == ~A ∨ ~B
bool lawDeMorgan(string s, string& r) {
    if (s.size() < 2 || s[0] != NOT || s[1] != '(') 
        return false;
    char op;
    string L, R;
    if (!splitExpression(s.substr(1), op, L, R)) 
        return false;
    if (op == AND) { r = "(!" + L + "|!" + R + ")"; 
    return true; }
    if (op == OR) { r = "(!" + L + "&!" + R + ")";
    return true; }
    return false;
}
// Law 5 : (A∨~A) == T  orr  (A∧~A) == T  orr ~T==F ~F==T
bool lawNegation(string s, string& r) {
    if (s == "!T") { r = "F"; 
    return true; }
    if (s == "!F") { r = "T";
    return true; }
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR))
        return false;
    if (!isComp(L, R)) 
        return false;
    r = (op == AND) ? "F" : "T";
    return true;
}
//Law 2: (A ∨ T) == T  or  (A ∧ F)== F
bool lawDomination(string s, string& r) {
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R)) 
        return false;
    if (op == AND && (L == "F" || R == "F")) { 
        r = "F"; 
        return true;
    }
    if (op == OR && (L == "T" || R == "T")) {
        r = "T";
        return true; }
    return false;
}
// Law 1: (A ∧ T) == A and (A ∨ F)== A
bool lawIdentity(string s, string& r) {
    char op;
    string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR)) 
        return false;
    string neutral = (op == AND) ? "T" : "F";
    if (L == neutral) { r = R;
    return true; }
    if (R == neutral) { r = L; 
    return true; }
    return false;
}
//Law 3: (A ∧ A) == A  and  (A ∨ A)==A
bool lawIdempotent(string s, string& r) {
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR)) 
        return false;
    if (L != R)
        return false;
    r = L;
    return true;
}
//Law 10: (A∨(A∧B)) == A    or  (A∧(A∨B)) == A 
bool lawAbsorption(string s, string& r) {
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR)) 
        return false;
    char inner = (op == OR) ? AND : OR;
    if (hasOpChild(R, inner, L)) {
        r = L;
        return true; }
    if (hasOpChild(L, inner, R)) {
        r = R; 
        return true; }
    return false;
}
//  Law 8: ((A∧B)∨(A∧~B)) == (A∧(B∨~B)) or  (A∧(B∨~B))== ((A∧B)∨(A∧~B))
bool lawDistributive(string s, string& r) {
    char op; 
    string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR)) return false;
    char inner = (op == OR) ? AND : OR;

    char o1, o2; string a, b, c, d;
    if (splitExpression(L, o1, a, b) && o1 == inner && splitExpression(R, o2, c, d) && o2 == inner) {
        if (a == c && isComp(b, d)) { r = "(" + a + inner + "(" + b + op + d + "))";
        return true; }
        if (a == d && isComp(b, c)) { r = "(" + a + inner + "(" + b + op + c + "))";
        return true; }
        if (b == c && isComp(a, d)) { r = "(" + b + inner + "(" + a + op + d + "))";
        return true; }
        if (b == d && isComp(a, c)) { r = "(" + b + inner + "(" + a + op + c + "))";
        return true; }
    }
    char o; string x, y;
    if (splitExpression(R, o, x, y) && o == inner && (isComp(L, x) || isComp(L, y))) {
        r = "((" + L + op + x + ")" + inner + "(" + L + op + y + "))";
        return true;
    }
    if (splitExpression(L, o, x, y) && o == inner && (isComp(R, x) || isComp(R, y))) {
        r = "((" + x + op + R + ")" + inner + "(" + y + op + R + "))";
        return true;
    }
    return false;
}
// Law 7 : (A∧(B∧C)) = ((A∧B)∧C)
bool lawAssociative(string s, string& r) {
    char op; string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR))
        return false;
    char o; string a, b;
    if (!splitExpression(L, o, a, b) || o != op) 
        return false;
    r = "(" + a + op + "(" + b + op + R + "))";
    return true;
}
// Law 6: (B AND A) == (A AND B)
bool lawCommutative(string s, string& r) {
    char op; string L, R;
    if (!splitExpression(s, op, L, R) || (op != AND && op != OR)) 
        return false;
    if (L.find('(') != string::npos || R.find('(') != string::npos) 
        return false;
    if (L > R) { r = "(" + R + op + L + ")"; return true; }
    return false;
}

string lawName(int no) {
    string names[14] = { "", "Biconditional Law", "Contrapositive Law", "Conditional Law",
        "Double Negation Law", "De Morgan's Law", "Negation (Complement) Law", "Domination Law",
        "Identity Law", "Idempotent Law", "Absorption Law", "Distributive Law",
        "Associative Law", "Commutative Law" };
    return names[no];
}
bool tryLaw(int no, string s, string& r) {
    switch (no) {
    case 1:  return lawBiconditional(s, r);
    case 2:  return lawContrapositive(s, r);
    case 3:  return lawConditional(s, r);
    case 4:  return lawDoubleNegation(s, r);
    case 5:  return lawDeMorgan(s, r);
    case 6:  return lawNegation(s, r);
    case 7:  return lawDomination(s, r);
    case 8:  return lawIdentity(s, r);
    case 9:  return lawIdempotent(s, r);
    case 10: return lawAbsorption(s, r);
    case 11: return lawDistributive(s, r);
    case 12: return lawAssociative(s, r);
    case 13: return lawCommutative(s, r);
    }
    return false;
}

bool applyFirst(int no, string s, string& result) {
    string r;
    if (tryLaw(no, s, r)) { result = r; return true; }
    if (s[0] == NOT) {
        if (applyFirst(no, s.substr(1), r)) { result = "!" + r; 
        return true; }
        return false;
    }
    char op; 
    string L, R;
    if (splitExpression(s, op, L, R)) {
        if (applyFirst(no, L, r)) {
            result = "(" + r + op + R + ")"; 
            return true; }
        if (applyFirst(no, R, r)) { 
            result = "(" + L + op + r + ")"; 
            return true; }
    }
    return false;
}

int simplifyAll(string start, string steps[], string names[], int maxSteps) {
    string current = start;
    int count = 0;
    while (count < maxSteps) {
        bool changed = false;
        for (int law = 1; law <= 13 && !changed; law++) {
            string nextEq;
            if (applyFirst(law, current, nextEq)) {
                bool seen = (nextEq == start);            
                for (int k = 0; k < count; k++) if (steps[k] == nextEq)
                    seen = true;
                if (seen) 
                    return count;
                steps[count] = nextEq;
                names[count] = lawName(law);
                count++;
                current = nextEq;
                changed = true;
            }
        }
        if (!changed) 
            break;                           
    }
    return count;
}

bool eval(string s, bool val[]) {
    if (s == "T") 
        return true;
    if (s == "F")
        return false;
    if (s[0] == NOT) 
        return !eval(s.substr(1), val);
    char op; string L, R;
    if (splitExpression(s, op, L, R)) {
        bool a = eval(L, val), b = eval(R, val);
        if (op == AND) 
            return a && b;
        if (op == OR) 
            return a || b;
        if (op == IMP) 
            return !a || b;
        return a == b;                                     
    }
    return val[s[0] - 'a'];                               
}
bool checkEquivalent(string a, string b) {
    bool used[26] = { false };
    for (int i = 0; i < a.size(); i++)
        if (a[i] >= 'a' && a[i] <= 'z') 
            used[a[i] - 'a'] = true;
    for (int i = 0; i <b.size(); i++)
        if (b[i] >= 'a' && b[i] <= 'z')
            used[b[i] - 'a'] = true;
    char vars[26]; int n = 0;
    for (int i = 0; i < 26; i++) 
        if (used[i]) vars[n++] = 'a' + i;
    for (int i = 0; i < n; i++)
        cout << vars[i] << " ";
    cout << "| original  simplified" << endl;
    bool same = true;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool val[26] = { false };
        for (int i = 0; i < n; i++) {
            bool v = (((mask >> (n - 1 - i)) & 1) == 0);   
            val[vars[i] - 'a'] = v;
            cout << (v ? 'T' : 'F') << " ";
        }
        bool x = eval(a, val), y = eval(b, val);
        cout << "|    " << (x ? 'T' : 'F') << "          " << (y ? 'T' : 'F') << endl;
        if (x != y) 
            same = false;
    }
    return same;
}

string toDisplay(string s, bool unicode) {
    string out = "";
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (c == NOT) out += unicode ? NOT_u : "!";
        else if (c == AND) out += unicode ? " " + AND_u + " " : " & ";
        else if (c == OR)  out += unicode ? " " + OR_u + " " : " | ";
        else if (c == IMP) out += unicode ? " " + IMP_u + " " : " -> ";
        else if (c == IFF) out += unicode ? " " + IFF_u + " " : " <-> ";
        else out += c;
    }
    return out;
}
string showEq(string s, bool unicode) {
    while (s.size() >= 2 && s[0] == '(' && match(s, 0) == s.size() - 1)
        s = s.substr(1, s.size() - 2);
    return toDisplay(s, unicode);
}

void runSimplifier(string entered, string t) {
    bool useUnicode = true;                  
    string start = addBrackets(t);
    string steps[100], names[100];
    int count = simplifyAll(start, steps, names, 100);

    cout << "Original: " << entered << endl;
    for (int i = 0; i < count; i++)
        cout << "Step " << i + 1 << ": " << showEq(steps[i], useUnicode) << " [" << names[i] << "]" << endl;
    string finalEq = (count == 0) ? start : steps[count - 1];
    if (count == 0) cout << "No law applies; the equation is already in its simplest form." << endl;
    cout << "Final: " << showEq(finalEq, useUnicode) << endl;

    bool ok = checkEquivalent(start, finalEq);
    cout << "Truth-table check: " << (ok ? "EQUIVALENT" : "NOT EQUIVALENT") << endl;
}