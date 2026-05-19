#include <iostream>
#include <string>

using namespace std;

enum State { A, B, C, D, E, DEAD };

State transition(State current, char c) {
    switch (current) {
        case A:
            if (c == 'a') return B;
            if (c == 'b') return DEAD;
            return DEAD;
        case B:
            if (c == 'a') return C;
            if (c == 'b') return D;
            return DEAD;
        case C:
            if (c == 'a') return B;
            if (c == 'b') return E;
            return DEAD;
        case D:
            if (c == 'a') return B;
            if (c == 'b') return D;
            return DEAD;
        case E:
            if (c == 'a') return B;
            if (c == 'b') return E;
            return DEAD;
        case DEAD:
            return DEAD;
    }
    return DEAD;
}


bool isAccept(State s) {
    return (s == B || s == D || s == E);
}

string stateName(State s) {
    switch (s) {
        case A:    return "A";
        case B:    return "B (accept)";
        case C:    return "C";
        case D:    return "D (accept)";
        case E:    return "E (accept)";
        case DEAD: return "DEAD";
    }
    return "?";
}

bool runDFA(const string& input, bool verbose = true) {
    State current = A;

    if (verbose) {
        cout << "  Input: \"" << input << "\"" << endl;
        cout << "  Trace: " << stateName(current);
    }

    for (char c : input) {
        if (c != 'a' && c != 'b') {
            if (verbose)
                cout << "\n  Invalid symbol '" << c << "' — REJECTED" << endl;
            return false;
        }
        current = transition(current, c);
        if (verbose)
            cout << " --" << c << "--> " << stateName(current);
    }

    bool accepted = isAccept(current);
    if (verbose)
        cout << "\n  Result: " << (accepted ? "ACCEPTED ✓" : "REJECTED ✗") << endl;
    return accepted;
}

int main() {
    cout << " DFA for RE: ab* + [a*(b+)* + ab]+" << endl;
    cout << " Alphabet: {a, b}" << endl;
    cout << " Accept states: B, D, E" << endl;
    cout << endl;




    struct TestCase {
        string input;
        bool expected;
        string reason;
    };

    TestCase tests[] = {

        {"ab",     true,  "Matches ab (ab* with zero extra b, also matches ab in [..]+)"},
        {"abb",    true,  "Matches ab* (one a, multiple b's)"},
        {"aabb",   true,  "Matches [a*(b+)*]+ — aa then bb"},
        {"abbb",   true,  "Matches ab* (a followed by b+)"},

        {"b",      false, "No leading a — rejected by DFA at start"},
    };

    int passed = 0;
    int total  = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < total; i++) {
        cout << "Test " << (i+1) << ": " << tests[i].reason << endl;
        bool result = runDFA(tests[i].input);
        bool correct = (result == tests[i].expected);
        cout << "  Expected: " << (tests[i].expected ? "ACCEPT" : "REJECT")
             << " | Got: " << (result ? "ACCEPT" : "REJECT")
             << " | " << (correct ? "PASS ✓" : "FAIL ✗") << endl;
        if (correct) passed++;
        cout << endl;
    }


    cout << " Results: " << passed << "/" << total << " tests passed" << endl;


    return 0;
}
