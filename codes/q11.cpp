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
    {"RegisterPatient", {"PatientArrived"}, {"Registered"}, {}},
    {"MedicalExamination", {"Registered"}, {"Examined"}, {}},
    {"CheckBedAvailability", {"Registered"}, {"BedAvailable"}, {}},
    {"AllocateBed", {"Examined", "BedAvailable"}, {"BedAllocated"}, {"BedAvailable"}},
    {"ConfirmAdmission", {"Registered", "Examined", "BedAllocated"}, {"Admitted"}, {}}
};

set<string> state = {"PatientArrived"};
vector<string> goals = {"Admitted"};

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
//     A stack for goals/actions and a set for the current state.
// Q7. How is an action identified on the stack?
//     It is pushed as "DO:<index>" to distinguish it from facts.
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
