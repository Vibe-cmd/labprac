#include <iostream>
#include <string>
#include <stack>
using namespace std;

const int NA = 5, MAXC = 3;
string actName[NA] = {"RegisterPatient", "MedicalExamination", "CheckBedAvailability", "AllocateBed", "ConfirmAdmission"};
string pre[NA][MAXC] = {
    {"PatientArrived", "", ""},
    {"Registered", "", ""},
    {"Registered", "", ""},
    {"Examined", "BedAvailable", ""},
    {"Registered", "Examined", "BedAllocated"}
};
string addList[NA][MAXC] = {
    {"Registered", "", ""},
    {"Examined", "", ""},
    {"BedAvailable", "", ""},
    {"BedAllocated", "", ""},
    {"Admitted", "", ""}
};
string delList[NA][MAXC] = {
    {"", "", ""},
    {"", "", ""},
    {"", "", ""},
    {"BedAvailable", "", ""},
    {"", "", ""}
};

const int NG = 1;
string goals[NG] = {"Admitted"};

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
    addFact("PatientArrived");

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
// The hospital admission process is modelled with STRIPS actions: each has a
// precondition list, an add list and a delete list. Initially only
// PatientArrived is true and the goal is Admitted. Goal Stack Planning pushes
// the goal on the stack. Since Admitted is false, ConfirmAdmission (which adds
// it) is pushed with its preconditions Registered, Examined and BedAllocated.
// These subgoals are solved the same way, recursively pushing RegisterPatient,
// MedicalExamination, CheckBedAvailability and AllocateBed. Whenever an action
// reaches the top with all preconditions satisfied it is executed, the state is
// updated and the action is appended to the plan, giving a valid sequence of
// hospital activities.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the initial and goal states?
//     Initial: PatientArrived. Goal: Admitted.
// Q2. Why must registration come first?
//     Every later activity has Registered as a precondition.
// Q3. How does goal stack planning find this order?
//     By working backward from Admitted through the preconditions of each action.
// Q4. What is a subgoal?
//     A precondition that must be achieved before the parent action can run.
// Q5. Why does AllocateBed delete BedAvailable?
//     Once allocated, the bed is no longer free.
// Q6. What data structures are used?
//     A stack for goals/actions and a string array for the current state.
// Q7. How is an action identified on the stack?
//     It is pushed as "DO:<action name>" to distinguish it from facts.
// Q8. What is means-ends analysis?
//     Reducing the difference between current and goal state by choosing relevant actions.
// Q9. What if a precondition can never be achieved?
//     Planning fails because no action adds that fact.
// Q10. Could MedicalExamination and CheckBedAvailability run in parallel?
//     Yes; both only need Registered. Partial order planning would show this.
// Q11. Why is Goal Stack Planning called linear?
//     It solves one goal completely before moving on to the next.
// Q12. What is a plan?
//     An ordered sequence of actions that achieves the goal from the initial state.
// Q13. What is the role of the ALL_GOALS entry?
//     It checks at the end that every goal is still true.
// Q14. What is the frame problem?
//     Deciding which facts stay unchanged after an action.
// Q15. What is the complexity of classical planning?
//     PSPACE-complete in general.
// Q16. Give the plan generated by the program.
//     RegisterPatient, MedicalExamination, CheckBedAvailability, AllocateBed, ConfirmAdmission.
