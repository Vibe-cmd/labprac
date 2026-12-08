#include <iostream>
#include <string>
using namespace std;

const int NC = 5, SLOTS = 4, ROOMS = 3, NV = SLOTS * ROOMS;
string course[NC] = {"AI", "CN", "DBMS", "OS", "ML"};
string faculty[NC] = {"A", "B", "A", "C", "B"};
int group[NC] = {1, 1, 2, 2, 3};
int value[NC];

bool clash(int a, int b) {
    return faculty[a] == faculty[b] || group[a] == group[b];
}

bool backtrack(int c, bool domain[NC][NV]) {
    if (c == NC) return true;
    for (int v = 0; v < NV; v++) {
        if (!domain[c][v]) continue;
        value[c] = v;

        bool d[NC][NV];
        for (int i = 0; i < NC; i++)
            for (int w = 0; w < NV; w++) d[i][w] = domain[i][w];

        bool wipeout = false;
        for (int o = c + 1; o < NC; o++) {
            int left = 0;
            for (int w = 0; w < NV; w++) {
                bool sameSlot = (w / ROOMS == v / ROOMS);
                if (w == v || (sameSlot && clash(c, o))) d[o][w] = false;
                if (d[o][w]) left++;
            }
            if (left == 0) wipeout = true;
        }
        if (!wipeout && backtrack(c + 1, d)) return true;
    }
    return false;
}

int main() {
    cout << "Variables   : AI, CN, DBMS, OS, ML\n";
    cout << "Domain      : (Slot 1-4, Room 1-3) = 12 values each\n";
    cout << "Constraints : no two courses in the same (slot, room);\n";
    cout << "              same faculty or same group -> different slots\n\n";

    bool domain[NC][NV];
    for (int i = 0; i < NC; i++)
        for (int w = 0; w < NV; w++) domain[i][w] = true;

    if (!backtrack(0, domain)) {
        cout << "No valid timetable\n";
        return 0;
    }

    cout << "Timetable (using backtracking + forward checking) :\n";
    for (int c = 0; c < NC; c++)
        cout << "  " << course[c] << " (Faculty " << faculty[c] << ", Group " << group[c]
             << ") -> Slot " << value[c] / ROOMS + 1 << ", Room " << value[c] % ROOMS + 1 << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 5 courses.
// Domains    : 12 (slot, room) pairs, value v -> slot v/3, room v%3.
// Constraints: (1) two courses cannot use the same room in the same slot,
//              (2) courses with the same faculty or student group must be in
//              different slots.
// backtrack() assigns a value to course c and then performs FORWARD CHECKING:
// it copies the domains and removes, from every unassigned course, the values
// that would now violate a constraint. If any future course is left with an
// empty domain (domain wipe-out), this value is rejected immediately without
// going deeper. Each call works on its own copy d[][] of the domains, so the
// caller's domains stay unchanged and backtracking needs no undo step. The final timetable shows slot and room per course.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the variables, domains and constraints?
//     Courses; (slot, room) pairs; no room double-booking, no faculty/group clash.
// Q2. What is forward checking?
//     After each assignment, delete inconsistent values from unassigned variables' domains.
// Q3. What is a domain wipe-out?
//     When a variable's domain becomes empty, so the current path cannot succeed.
// Q4. How is forward checking better than plain backtracking?
//     It detects failure earlier and explores fewer nodes.
// Q5. Why is the domain table copied into d[][] at each level?
//     Each recursion level prunes its own copy, so backtracking restores domains automatically.
// Q6. Which constraints are binary here?
//     All of them: each involves a pair of courses.
// Q7. What is arc consistency and how does it differ from forward checking?
//     AC-3 checks all pairs of variables repeatedly; forward checking checks only current vs future.
// Q8. What is the MRV heuristic?
//     Choose the variable with the fewest remaining legal values next.
// Q9. How would MRV be added here?
//     Instead of course c in order, pick the unassigned course with the smallest domain.
// Q10. Which courses clash?
//     AI-CN (Group 1), AI-DBMS (Faculty A), CN-ML (Faculty B), DBMS-OS (Group 2).
// Q11. Can non-clashing courses share a slot?
//     Yes, if they use different rooms.
// Q12. How does this differ from the search-based solution?
//     CSP uses explicit variables, domains and constraint propagation instead of generic states.
// Q13. What is the worst-case complexity?
//     Still O(d^n) = O(12^5), but pruning makes it much faster in practice.
// Q14. What is a constraint graph for this problem?
//     Courses are nodes; edges connect courses that share faculty or group.
// Q15. What is the least constraining value heuristic?
//     Try the value that removes the fewest options from other variables.
// Q16. How would you add soft constraints like "no class in slot 4"?
//     Add a cost and prefer lower-cost values, turning it into an optimisation problem.
