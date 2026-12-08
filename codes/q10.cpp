#include <iostream>
#include <string>
#include <stack>
using namespace std;

const int NA = 6, MAXC = 3;
string actName[NA] = {"TurnOnMainPower", "SwitchOnLights", "SwitchOnAC", "DisarmSecurity", "UnlockDoor", "OpenCurtains"};
string pre[NA][MAXC] = {
    {"", "", ""},
    {"PowerOn", "", ""},
    {"PowerOn", "", ""},
    {"PowerOn", "", ""},
    {"SecurityDisarmed", "DoorLocked", ""},
    {"PowerOn", "CurtainsClosed", ""}
};
string addList[NA][MAXC] = {
    {"PowerOn", "", ""},
    {"LightsOn", "", ""},
    {"ACOn", "", ""},
    {"SecurityDisarmed", "", ""},
    {"DoorUnlocked", "", ""},
    {"CurtainsOpen", "", ""}
};
string delList[NA][MAXC] = {
    {"", "", ""},
    {"", "", ""},
    {"", "", ""},
    {"", "", ""},
    {"DoorLocked", "", ""},
    {"CurtainsClosed", "", ""}
};

const int NG = 4;
string goals[NG] = {"LightsOn", "ACOn", "DoorUnlocked", "CurtainsOpen"};

string state[20];
int stateCount = 0;

bool hasFact(string f) {
    for (int i = 0; i < stateCount; i++)
        if (state[i] == f) return true;
    return false;
}

void addFact(string f) {
    if (f != "" && !hasFact(f)) state[stateCount++] = f;
}

void removeFact(string f) {
    for (int i = 0; i < stateCount; i++)
        if (state[i] == f) {
            state[i] = state[stateCount - 1];
            stateCount--;
            return;
        }
}

int findAction(string goal) {
    for (int i = 0; i < NA; i++)
        for (int k = 0; k < MAXC; k++)
            if (addList[i][k] == goal) return i;
    return -1;
}

int actionIndex(string name) {
    for (int i = 0; i < NA; i++)
        if (actName[i] == name) return i;
    return -1;
}

bool ready(int a) {
    for (int k = 0; k < MAXC; k++)
        if (pre[a][k] != "" && !hasFact(pre[a][k])) return false;
    return true;
}

void pushPreconditions(stack<string> &st, int a) {
    for (int k = MAXC - 1; k >= 0; k--)
        if (pre[a][k] != "") st.push(pre[a][k]);
}

int main() {
    addFact("DoorLocked");
    addFact("CurtainsClosed");

    stack<string> st;
    string plan[20];
    int planLen = 0;

    st.push("ALL_GOALS");
    for (int i = NG - 1; i >= 0; i--) st.push(goals[i]);

    int steps = 0;
    while (!st.empty() && steps < 100) {
        steps++;
        string top = st.top();
        st.pop();

        if (top == "ALL_GOALS") {
            for (int i = 0; i < NG; i++)
                if (!hasFact(goals[i])) {
                    st.push("ALL_GOALS");
                    st.push(goals[i]);
                }
            continue;
        }

        if (top.substr(0, 3) == "DO:") {
            int a = actionIndex(top.substr(3));
            if (!ready(a)) {
                st.push(top);
                pushPreconditions(st, a);
                continue;
            }
            for (int k = 0; k < MAXC; k++) removeFact(delList[a][k]);
            for (int k = 0; k < MAXC; k++) addFact(addList[a][k]);
            plan[planLen++] = actName[a];
            cout << "  Execute " << actName[a] << "\n";
            continue;
        }

        if (hasFact(top)) {
            cout << "Goal " << top << " is already true\n";
            continue;
        }
        int a = findAction(top);
        if (a == -1) {
            cout << "No action achieves " << top << "\n";
            return 0;
        }
        cout << "Goal " << top << " -> push action " << actName[a] << " and its preconditions\n";
        st.push("DO:" + actName[a]);
        pushPreconditions(st, a);
    }

    cout << "\nFinal Plan :\n";
    for (int i = 0; i < planLen; i++)
        cout << i + 1 << ". " << plan[i] << "\n";
    cout << "\nFinal State : ";
    for (int i = 0; i < stateCount; i++) cout << state[i] << " ";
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
