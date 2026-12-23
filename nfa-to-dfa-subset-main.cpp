#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <queue>

using namespace std;

struct NFATransition {
    map<char, set<int>> move;
    set<int> eps;
};

set<int> epsilonClosure(const vector<NFATransition>& nfa, const set<int>& states) {
    set<int> closure = states;
    queue<int> q;
    for (int s : states) q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : nfa[u].eps) {
            if (closure.insert(v).second) {
                q.push(v);
            }
        }
    }
    return closure;
}

set<int> moveOnSymbol(const vector<NFATransition>& nfa, const set<int>& states, char ch) {
    set<int> result;
    for (int s : states) {
        auto it = nfa[s].move.find(ch);
        if (it != nfa[s].move.end()) {
            result.insert(it->second.begin(), it->second.end());
        }
    }
    return result;
}

int main() {
    vector<NFATransition> nfa(8);


    nfa[0].move['b'].insert(1);
    nfa[1].move['a'].insert(2);
    nfa[2].eps.insert(0);
    nfa[2].eps.insert(3);


    nfa[3].move['b'].insert(3);
    nfa[3].move['a'].insert(4);
    nfa[4].eps.insert(3);
    nfa[4].eps.insert(5);


    nfa[5].move['a'].insert(5);
    nfa[5].move['b'].insert(6);
    nfa[6].move['a'].insert(7);
    nfa[7].move['a'].insert(5);
    nfa[7].move['b'].insert(5);

    const int nfaAccept = 5;
    const vector<char> alphabet = {'a', 'b'};

    map<set<int>, int> dfaStateId;
    vector<set<int>> dfaStates;
    vector<map<char, int>> dfaTrans;
    vector<bool> dfaAccept;

    set<int> startClosure = epsilonClosure(nfa, {0});
    dfaStateId[startClosure] = 0;
    dfaStates.push_back(startClosure);
    dfaTrans.push_back({});
    dfaAccept.push_back(startClosure.count(nfaAccept) > 0);

    queue<int> q;
    q.push(0);

    while (!q.empty()) {
        int d = q.front();
        q.pop();

        for (char ch : alphabet) {
            set<int> nextClosure = epsilonClosure(nfa, moveOnSymbol(nfa, dfaStates[d], ch));
            if (nextClosure.empty()) {
                dfaTrans[d][ch] = -1;
                continue;
            }

            if (dfaStateId.find(nextClosure) == dfaStateId.end()) {
                int newId = static_cast<int>(dfaStates.size());
                dfaStateId[nextClosure] = newId;
                dfaStates.push_back(nextClosure);
                dfaTrans.push_back({});
                dfaAccept.push_back(nextClosure.count(nfaAccept) > 0);
                q.push(newId);
            }
            dfaTrans[d][ch] = dfaStateId[nextClosure];
        }
    }

    cout << "Total DFA States (excluding dead state): " << dfaStates.size() << endl;

    ifstream MyReadFile("filename.txt");
    if (!MyReadFile.is_open()) {
        cerr << "Error: Could not open filename.txt" << endl;
        return 1;
    }

    string line;
    while (getline(MyReadFile, line)) {

        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == string::npos) continue;
        size_t end = line.find_last_not_of(" \t\r\n");
        string input = line.substr(start, end - start + 1);

        int state = 0;
        bool validAlphabet = true;

        cout << "\nInput: " << input << endl;
        cout << "Trace: q0";

        for (char ch : input) {
            if (ch != 'a' && ch != 'b') {
                validAlphabet = false;
                break;
            }
            state = dfaTrans[state][ch];
            if (state == -1) {
                cout << " --(" << ch << ")--> DEAD";
                break;
            }
            cout << " --(" << ch << ")--> q" << state;
        }
        cout << endl;

        if (validAlphabet && state != -1 && dfaAccept[state]) {
            cout << input << " : Accepted (DFA)" << endl;
        } else {
            cout << input << " : Rejected (DFA)" << endl;
        }
    }

    MyReadFile.close();
    return 0;
}
