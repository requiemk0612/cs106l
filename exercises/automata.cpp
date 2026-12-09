#include <iostream>
#include <map>
#include <utility>
#include <set>
#include <string>
#include <cctype>
using namespace std;

struct DFA {
    map<pair<int, char>, int> transitions;
    set<int> acceptStates;
    set<char> alphabet;
    int startState;
};

struct NFA {
    multimap<pair<int, char>, int> transitions;
    set<int> acceptStates;
    set<char> alphabet;
    int startState;
};

bool SimulateDFA(DFA& d, string input);

bool SimulateNFA(NFA& d, string input);

DFA LoadEmailDFA();

bool IsEmailAddress(string input);

int main() {
    
}

bool SimulateDFA(DFA& d, string input) {
    int currState = d.startState;
    for (string::iterator itr = input.begin(); itr != input.end(); ++itr) {
        if (!d.alphabet.count(*itr)) {
            cerr << "what's fucking going on? Error: input invalid" << endl;
            exit;
        } else {
            currState = d.transitions[make_pair(currState, *itr)];
        }
    }
    return d.acceptStates.find(currState) != d.acceptStates.end();
}

bool SimulateNFA(NFA& nfa, string input) {
    set<int> currStates;
    currStates.insert(nfa.startState);

    for (string::iterator itr_inp = input.begin(); itr_inp != input.end(); ++itr_inp) {
        set<int> nextStates;
        for (set<int>::iterator itr_cst = currStates.begin(); itr_cst != currStates.end(); ++itr_cst) {
            pair<multimap<pair<int, char>, int>::iterator, 
            multimap<pair<int, char>, int>::iterator> tran_pair = 
            nfa.transitions.equal_range(make_pair(*itr_cst, *itr_inp));
            
            for (; tran_pair.first != tran_pair.second; ++tran_pair.first) {
                nextStates.insert(tran_pair.first->second);
            }
        } 
    }

    for (set<int>::iterator itr = currStates.begin(); itr != currStates.end(); ++itr) {
        if (nfa.acceptStates.count(*itr)) {
            return true;
        }
    }
    return false;
}

bool IsEmailAddress(string input) {
    DFA emailChecker = LoadEmailDFA();

    for(string::iterator itr = input.begin(); itr != input.end(); ++itr) {
        if (isalnum(*itr)) {
            *itr = 'a';
        } else if (*itr != '.' && *itr != '@'){
            cerr << "Error: invalid input";
            return false;
        }
    }

    return SimulateDFA(emailChecker, input);
}

DFA LoadEmailDFA() {
    // how to RAII?
}