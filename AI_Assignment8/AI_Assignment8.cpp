#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

struct Rule {
    string condition1;
    string condition2;
    string conclusion;
};

bool backward_chaining(const string& goal,
                       const vector<string>& facts,
                       const vector<Rule>& rules,
                       unordered_set<string>& visited)
{
    if (visited.count(goal)) 
        return false;
    
    visited.insert(goal);

    for (const string& fact : facts) {
        if (fact == goal) {
            cout << "Goal '" << goal << "' is a known fact.\n";
            return true;
        }
    }

    cout << "Trying to prove '" << goal << "'...\n";

    for (const auto& rule : rules) {
        if (rule.conclusion == goal) {
            cout << "Using rule: IF " << rule.condition1 
                 << " AND " << rule.condition2 
                 << " THEN " << rule.conclusion << endl;

            bool cond1 = backward_chaining(rule.condition1, facts, rules, visited);
            bool cond2 = backward_chaining(rule.condition2, facts, rules, visited);

            if (cond1 && cond2) {
                cout << "Both conditions proved for '" << goal << "'. Success!\n";
                return true;
            }
        }
    }

    cout << "Could not prove '" << goal << "'.\n";
    return false;
}

int main() {

    vector<string> facts = {"A", "C"};

    vector<Rule> rules = {
        {"A", "C", "E"},
        {"E", "C", "D"},
        {"D", "C", "B"}
    };

    string goal = "B";   // <<< FIXED GOAL THAT WILL BE PROVEN

    unordered_set<string> visited;

    cout << "Attempting to prove: " << goal << "\n\n";

    if (backward_chaining(goal, facts, rules, visited))
        cout << "\nConclusion: Goal '" << goal << "' PROVEN.\n";
    else
        cout << "\nConclusion: Goal '" << goal << "' NOT proven.\n";

    return 0;
}
