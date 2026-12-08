#include <iostream>
#include <string>
using namespace std;

const int N = 5, DAYS = 3, SLOTS = 4;
string subject[N] = {"Artificial Intelligence", "Computer Networks", "DBMS", "Operating Systems", "Machine Learning"};
bool conflict[N][N];
int slotOf[N];

void addConflict(int a, int b) {
    conflict[a][b] = conflict[b][a] = true;
}

bool isSafe(int s, int t) {
    for (int o = 0; o < s; o++)
        if (conflict[s][o] && slotOf[o] == t) return false;
    return true;
}

bool solve(int s) {
    if (s == N) return true;
    for (int t = 0; t < DAYS * SLOTS; t++) {
        if (isSafe(s, t)) {
            slotOf[s] = t;
            if (solve(s + 1)) return true;
            slotOf[s] = -1;
        }
    }
    return false;
}

int main() {
    addConflict(0, 4);
    addConflict(0, 2);
    addConflict(1, 3);
    addConflict(2, 3);
    addConflict(1, 4);
    addConflict(0, 1);

    for (int i = 0; i < N; i++) slotOf[i] = -1;

    if (!solve(0)) {
        cout << "No valid timetable\n";
        return 0;
    }

    cout << "Examination Timetable\n";
    for (int i = 0; i < N; i++)
        cout << "  " << subject[i] << " : Day " << slotOf[i] / SLOTS + 1
             << ", Slot " << slotOf[i] % SLOTS + 1 << "\n";

    cout << "\nConflicting pairs (must differ) :\n";
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (conflict[i][j])
                cout << "  " << subject[i] << " - " << subject[j] << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Variables : the 5 subjects.
// Domain    : 12 time slots (3 days x 4 slots), slot t means Day t/4+1, Slot t%4+1.
// Constraint: if two subjects share students (conflict[a][b] = true) they must
//             not be given the same time slot.
// solve() is recursive backtracking search: it assigns a slot to subject s,
// checks with isSafe() that no already-assigned conflicting subject uses that
// slot, and moves to the next subject. If a subject has no safe slot the
// function returns false and the previous subject tries its next slot
// (backtracking). When all 5 subjects are assigned, the timetable is printed.
// Non-conflicting subjects may share a slot, which saves days.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is a Constraint Satisfaction Problem?
//     A problem defined by variables, domains and constraints; a solution satisfies all constraints.
// Q2. What are the variables, domains and constraints here?
//     Subjects; 12 time slots; conflicting subjects get different slots.
// Q3. What kind of constraint is "not simultaneous"?
//     A binary inequality constraint (slot[a] != slot[b]).
// Q4. What is backtracking search?
//     DFS that assigns one variable at a time and undoes assignments that lead to failure.
// Q5. What is a constraint graph?
//     Nodes are variables and edges connect variables that share a constraint.
// Q6. This problem is similar to which classic problem?
//     Graph colouring: slots are colours, conflicts are edges.
// Q7. What is the MRV heuristic?
//     Minimum Remaining Values: choose the variable with the fewest legal values first.
// Q8. What is the degree heuristic?
//     Choose the variable involved in the most constraints with unassigned variables.
// Q9. What is LCV?
//     Least Constraining Value: try the value that rules out the fewest options for others.
// Q10. What is forward checking?
//     After assigning, remove inconsistent values from neighbours' domains.
// Q11. What is arc consistency (AC-3)?
//     Every value of X has a compatible value in Y for each constraint X-Y.
// Q12. Worst-case complexity of backtracking?
//     O(d^n) where d = domain size and n = number of variables.
// Q13. Why can two subjects share a slot?
//     If they have no common students there is no clash.
// Q14. How would you add "at most two exams per day"?
//     Add a constraint in isSafe() counting exams already on that day.
// Q15. What is the difference between hard and soft constraints?
//     Hard must be satisfied; soft are preferences that can be violated at a cost.
// Q16. How is the day and slot computed from t?
//     Day = t / 4 + 1 and Slot = t % 4 + 1.
