#include <iostream>
#include <string>
using namespace std;

const int N = 7, MAXC = 2;
string actName[N] = {"Start", "BookVenue", "ConfirmSpeaker", "DistributeInvitations",
                     "InstallEquipment", "FinalPreparation", "Finish"};
string pre[N][MAXC] = {
    {"", ""},
    {"", ""},
    {"", ""},
    {"VenueBooked", "SpeakerConfirmed"},
    {"VenueBooked", ""},
    {"InvitationsSent", "EquipmentReady"},
    {"EventReady", ""}
};
string eff[N] = {"", "VenueBooked", "SpeakerConfirmed", "InvitationsSent", "EquipmentReady", "EventReady", ""};

int main() {
    bool before[N][N] = {{false}};
    bool inPlan[N] = {false};
    inPlan[0] = inPlan[N - 1] = true;
    before[0][N - 1] = true;

    int agendaStep[20];
    string agendaCond[20];
    int top = 0;
    for (int k = 0; k < MAXC; k++)
        if (pre[N - 1][k] != "") {
            agendaStep[top] = N - 1;
            agendaCond[top] = pre[N - 1][k];
            top++;
        }

    cout << "Causal Links :\n";
    while (top > 0) {
        top--;
        int consumer = agendaStep[top];
        string cond = agendaCond[top];

        for (int a = 1; a < N - 1; a++) {
            if (eff[a] != cond) continue;
            cout << "  " << actName[a] << " --" << cond << "--> " << actName[consumer] << "\n";
            before[a][consumer] = true;
            before[0][a] = true;
            before[a][N - 1] = true;
            if (!inPlan[a]) {
                inPlan[a] = true;
                for (int k = 0; k < MAXC; k++)
                    if (pre[a][k] != "") {
                        agendaStep[top] = a;
                        agendaCond[top] = pre[a][k];
                        top++;
                    }
            }
        }
    }

    cout << "\nOrdering Constraints :\n";
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (before[i][j]) cout << "  " << actName[i] << " < " << actName[j] << "\n";

    cout << "\nExecution Plan (stages of parallel steps) :\n";
    bool done[N] = {false};
    int stage = 1, finished = 0;
    while (finished < N) {
        int ready[N], count = 0;
        for (int j = 0; j < N; j++) {
            if (done[j] || !inPlan[j]) continue;
            bool ok = true;
            for (int i = 0; i < N; i++)
                if (before[i][j] && !done[i]) ok = false;
            if (ok) ready[count++] = j;
        }
        if (count == 0) break;
        cout << "  Stage " << stage++ << " : ";
        for (int k = 0; k < count; k++) {
            cout << actName[ready[k]] << "  ";
            done[ready[k]] = true;
            finished++;
        }
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Each symposium task is an action with preconditions and effects. Partial
// Order Planning starts with two dummy steps: Start (before everything) and
// Finish (whose precondition is the goal EventReady). An agenda holds open
// preconditions. For every open precondition, the program finds the action that
// produces it, records a causal link (producer --condition--> consumer) and an
// ordering constraint producer < consumer, and adds that action's own
// preconditions to the agenda. There are no delete effects here, so no threats
// need to be resolved. Only the necessary orderings are kept, so the plan is a
// partial order. Finally a topological sort groups the actions into stages:
// actions in the same stage have no ordering between them and can be done in
// parallel (e.g. BookVenue and ConfirmSpeaker).
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Partial Order Planning (POP)?
//     A planner that orders actions only when necessary, leaving others unordered.
// Q2. What are the Start and Finish steps?
//     Dummy actions: Start has the initial state as effects, Finish has the goal as preconditions.
// Q3. What is a causal link?
//     A --p--> B: action A achieves condition p needed by action B.
// Q4. What is an ordering constraint?
//     A < B means A must happen before B.
// Q5. What is an open precondition?
//     A precondition of some step that is not yet supported by a causal link.
// Q6. What is a threat in POP?
//     An action that could delete p and fall between A and B of a causal link A --p--> B.
// Q7. How are threats resolved?
//     Promotion (move threat after B) or demotion (move threat before A).
// Q8. Why are there no threats here?
//     None of the actions delete any condition.
// Q9. What is linearization?
//     Converting a partial order into a total order consistent with all constraints.
// Q10. Which actions can be done in parallel?
//     Those with no ordering path between them, e.g. BookVenue and ConfirmSpeaker.
// Q11. Advantage of POP over total order planning?
//     Flexibility, parallel execution and less commitment (least commitment strategy).
// Q12. What is the least commitment strategy?
//     Delaying decisions (like ordering) until they are forced.
// Q13. When is a partial order plan complete?
//     When every precondition has a causal link and there are no unresolved threats.
// Q14. Which algorithm produces the stages?
//     Topological sorting (Kahn's style) of the ordering graph.
// Q15. What is the goal for this problem?
//     EventReady, the precondition of Finish.
// Q16. Is POP a search in state space or plan space?
//     Plan space: each node is a partial plan.
