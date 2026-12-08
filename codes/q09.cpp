#include <iostream>
#include <string>
#include <stack>
using namespace std;

const int NA = 4, MAXC = 3;
string actName[NA] = {"MoveToStorage", "PickPackage", "MoveToLoading", "PlaceOnVehicle"};
string pre[NA][MAXC] = {
    {"RobotAtLoading", "", ""},
    {"RobotAtStorage", "PackageAtStorage", "HandEmpty"},
    {"RobotAtStorage", "", ""},
    {"Holding", "RobotAtLoading", ""}
};
string addList[NA][MAXC] = {
    {"RobotAtStorage", "", ""},
    {"Holding", "", ""},
    {"RobotAtLoading", "", ""},
    {"PackageOnVehicle", "HandEmpty", ""}
};
string delList[NA][MAXC] = {
    {"RobotAtLoading", "", ""},
    {"PackageAtStorage", "HandEmpty", ""},
    {"RobotAtStorage", "", ""},
    {"Holding", "", ""}
};

const int NG = 1;
string goals[NG] = {"PackageOnVehicle"};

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
    addFact("RobotAtLoading");
    addFact("PackageAtStorage");
    addFact("HandEmpty");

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
// The world is described by a set of facts (state). Each action is written in
// STRIPS form with a precondition list, an add list and a delete list. Goal
// Stack Planning keeps a stack that initially holds the goal(s) above a special
// ALL_GOALS entry. Repeatedly the top is popped:
//  - If it is a fact already true in the state, it is simply removed.
//  - If it is a fact not true, an action whose add list contains it is chosen;
//    "DO:action" is pushed and then all its preconditions are pushed on top.
//  - If it is "DO:action" and all preconditions hold, the action is executed:
//    delete-list facts are removed, add-list facts are inserted and the action is
//    appended to the plan (otherwise the unmet preconditions are pushed again).
//  - ALL_GOALS rechecks every goal so that interacting goals are not lost.
// For the warehouse robot this gives: MoveToStorage, PickPackage, MoveToLoading,
// PlaceOnVehicle.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Goal Stack Planning?
//     A linear planning method that uses a stack of goals and actions, working backward from goals.
// Q2. What is STRIPS representation?
//     Describing actions by preconditions, add list and delete list.
// Q3. What is a precondition?
//     A fact that must be true before an action can be applied.
// Q4. What are the add list and delete list?
//     Facts made true and facts made false by the action.
// Q5. Is Goal Stack Planning forward or backward?
//     Backward (goal-driven), but actions are executed forward on the state.
// Q6. Why are preconditions pushed after the action?
//     So they are solved first; the action is popped only after them.
// Q7. Why is the ALL_GOALS (conjunctive goal) check needed?
//     Achieving one goal may undo another; it re-verifies all goals at the end.
// Q8. What is the Sussman anomaly?
//     A blocks-world case where linear goal-stack planning gives a non-optimal plan.
// Q9. What is the frame problem?
//     Specifying what does NOT change after an action; STRIPS assumes unchanged unless deleted.
// Q10. What are the initial state and goal state here?
//     Initial: robot at loading, package at storage, hand empty. Goal: package on vehicle.
// Q11. What happens if no action can achieve a goal?
//     Planning fails; the program reports it.
// Q12. How is the state stored?
//     As a string array of true facts; addFact() avoids duplicates and hasFact() searches it.
// Q13. Difference between linear and non-linear planning?
//     Linear solves goals one at a time in order; non-linear (POP) interleaves them.
// Q14. What is the output of a planner?
//     A sequence of actions that transforms the initial state into the goal state.
// Q15. Why recheck preconditions before executing an action?
//     Earlier actions may have deleted a precondition that was true before.
// Q16. Give real-life applications of AI planning.
//     Robot task planning, logistics, manufacturing, space missions.
// Q17. What is the plan generated for this problem?
//     MoveToStorage, PickPackage, MoveToLoading, PlaceOnVehicle.
