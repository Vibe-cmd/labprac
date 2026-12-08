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
    {"MoveToStorage", {"RobotAtLoading"}, {"RobotAtStorage"}, {"RobotAtLoading"}},
    {"PickPackage", {"RobotAtStorage", "PackageAtStorage", "HandEmpty"}, {"Holding"}, {"PackageAtStorage", "HandEmpty"}},
    {"MoveToLoading", {"RobotAtStorage"}, {"RobotAtLoading"}, {"RobotAtStorage"}},
    {"PlaceOnVehicle", {"Holding", "RobotAtLoading"}, {"PackageOnVehicle", "HandEmpty"}, {"Holding"}}
};

set<string> state = {"RobotAtLoading", "PackageAtStorage", "HandEmpty"};
vector<string> goals = {"PackageOnVehicle"};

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
// Q12. Why is the state kept as a set?
//     Fast lookup and no duplicate facts.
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
