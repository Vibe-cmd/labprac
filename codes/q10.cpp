#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <stack>
using namespace std;

struct Action {
    string name;
    vector<string> pre, add, del;
};

vector<Action> actions = {
    {"TurnOnMainPower", {}, {"PowerOn"}, {}},
    {"SwitchOnLights", {"PowerOn"}, {"LightsOn"}, {}},
    {"SwitchOnAC", {"PowerOn"}, {"ACOn"}, {}},
    {"DisarmSecurity", {"PowerOn"}, {"SecurityDisarmed"}, {}},
    {"UnlockDoor", {"SecurityDisarmed", "DoorLocked"}, {"DoorUnlocked"}, {"DoorLocked"}},
    {"OpenCurtains", {"PowerOn", "CurtainsClosed"}, {"CurtainsOpen"}, {"CurtainsClosed"}}
};

set<string> state = {"DoorLocked", "CurtainsClosed"};
vector<string> goals = {"LightsOn", "ACOn", "DoorUnlocked", "CurtainsOpen"};

int findAction(string goal) {
    for (int i = 0; i < (int)actions.size(); i++)
        for (string a : actions[i].add)
            if (a == goal) return i;
    return -1;
}

int main() {
    stack<string> st;
    vector<string> plan;
    st.push("ALL_GOALS");
    for (int i = goals.size() - 1; i >= 0; i--) st.push(goals[i]);

    int steps = 0;
    while (!st.empty() && steps++ < 100) {
        string top = st.top();
        st.pop();

        if (top == "ALL_GOALS") {
            for (string g : goals)
                if (!state.count(g)) { st.push("ALL_GOALS"); st.push(g); }
            continue;
        }

        if (top.substr(0, 3) == "DO:") {
            Action &a = actions[stoi(top.substr(3))];
            bool ready = true;
            for (string p : a.pre)
                if (!state.count(p)) ready = false;
            if (!ready) {
                st.push(top);
                for (int k = a.pre.size() - 1; k >= 0; k--)
                    if (!state.count(a.pre[k])) st.push(a.pre[k]);
                continue;
            }
            for (string d : a.del) state.erase(d);
            for (string ad : a.add) state.insert(ad);
            plan.push_back(a.name);
            cout << "  Execute " << a.name << "\n";
            continue;
        }

        if (state.count(top)) {
            cout << "Goal " << top << " is already true\n";
            continue;
        }
        int id = findAction(top);
        if (id == -1) {
            cout << "No action achieves " << top << "\n";
            return 0;
        }
        cout << "Goal " << top << " -> push action " << actions[id].name << " and its preconditions\n";
        st.push("DO:" + to_string(id));
        for (int k = actions[id].pre.size() - 1; k >= 0; k--)
            st.push(actions[id].pre[k]);
    }

    cout << "\nFinal Plan :\n";
    for (int i = 0; i < (int)plan.size(); i++)
        cout << i + 1 << ". " << plan[i] << "\n";
    cout << "\nFinal State : ";
    for (string s : state) cout << s << " ";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The house is described by a set of true facts. Initially the door is locked,
// the curtains are closed and the main power is off. Each smart-home action is
// a STRIPS operator with preconditions, an add list and a delete list (e.g. the
// lights and AC need PowerOn, the smart lock needs the security system to be
// disarmed). Goal Stack Planning pushes the four goals onto a stack (above an
// ALL_GOALS check). When an unsatisfied goal is on top, an action that adds it
// is pushed along with its preconditions; when an action reaches the top with
// all preconditions true it is executed and added to the plan. Goals that are
// already true are just popped. The ALL_GOALS entry finally verifies that all
// four conditions hold together.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is the goal state for the smart home?
//     LightsOn, ACOn, DoorUnlocked and CurtainsOpen all true.
// Q2. What is Goal Stack Planning?
//     A backward-chaining linear planner using a stack of goals and actions.
// Q3. How is an action represented?
//     As name + precondition list + add list + delete list (STRIPS).
// Q4. Why does TurnOnMainPower appear only once in the plan?
//     After it runs, PowerOn stays true and later goals find it already satisfied.
// Q5. What is a conjunctive goal?
//     A goal made of several facts that must all be true together.
// Q6. Why are goals pushed in reverse order?
//     So that the first goal in the list ends up on top and is solved first.
// Q7. What happens when a goal is already true?
//     It is simply popped; no action is needed.
// Q8. What does the delete list of UnlockDoor do?
//     It removes DoorLocked from the state.
// Q9. What is the closed-world assumption?
//     Any fact not in the state is considered false.
// Q10. What is the limitation of goal stack planning?
//     It can produce non-optimal plans when goals interact (Sussman anomaly).
// Q11. How does the planner choose an action?
//     It picks the first action whose add list contains the goal.
// Q12. What if two actions achieve the same goal?
//     A choice must be made; a smarter planner would backtrack or use heuristics.
// Q13. What is the difference between planning and searching?
//     Planning reasons with structured action descriptions, not just atomic states.
// Q14. Why is precondition checking repeated before execution?
//     Other actions executed in between may have changed the state.
// Q15. Is this plan a total order or partial order?
//     Total order: a single sequence of actions.
// Q16. Give an application of such planning in IoT.
//     Home automation routines that prepare a house before arrival.
