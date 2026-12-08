#include <iostream>
#include <string>
using namespace std;

const int NC = 6, NR = 5;
string course[NC] = {"AI", "DBMS", "CN", "OS", "ML", "TOC"};
int strength[NC] = {60, 45, 80, 30, 50, 40};
string room[NR] = {"R101", "R102", "R201", "R202", "Hall"};
int capacity[NR] = {50, 40, 65, 35, 100};
int roomOf[NC];

bool isSafe(int c, int r) {
    if (capacity[r] < strength[c]) return false;
    for (int o = 0; o < c; o++)
        if (roomOf[o] == r) return false;
    return true;
}

bool solve(int c) {
    if (c == NC) return true;
    for (int r = 0; r < NR; r++) {
        if (isSafe(c, r)) {
            roomOf[c] = r;
            if (solve(c + 1)) return true;
            roomOf[c] = -1;
        }
    }
    return false;
}

int main() {
    for (int i = 0; i < NC; i++) roomOf[i] = -1;

    cout << "Domains after capacity check :\n";
    for (int c = 0; c < NC; c++) {
        cout << "  " << course[c] << " (" << strength[c] << ") : ";
        for (int r = 0; r < NR; r++)
            if (capacity[r] >= strength[c]) cout << room[r] << " ";
        cout << "\n";
    }

    if (solve(0)) {
        cout << "\nValid Allocation :\n";
        for (int c = 0; c < NC; c++)
            cout << "  " << course[c] << " -> " << room[roomOf[c]] << "\n";
    } else {
        cout << "\nNo valid allocation exists.\n";
        cout << "Reason : " << NC << " courses run at the same time but only " << NR
             << " classrooms exist, so one room would be shared (all-different violated).\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 6 courses.
// Domains    : the 5 classrooms.
// Constraints: (1) capacity[room] >= strength[course] (unary constraint),
//              (2) no classroom is given to two courses (all-different).
// The program first prints each course's domain after removing rooms that are
// too small (node consistency). Then recursive backtracking assigns a room to
// each course, checking both constraints with isSafe(); on failure it undoes
// the last choice and tries the next room. As per the problem statement, there
// are 6 courses but only 5 classrooms in the same time period, so by the
// pigeonhole principle no assignment can satisfy all-different; backtracking
// explores all options and correctly reports that no valid allocation exists.
// Change NR to 6 and add a sixth room (or remove a course) and the same code
// prints a valid allocation.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the variables and domains?
//     Variables are courses; domains are classrooms.
// Q2. What is a unary constraint here?
//     Room capacity must be at least the course strength.
// Q3. What is the all-different constraint?
//     No two variables may take the same value (no room shared).
// Q4. What is node consistency?
//     Removing values from a domain that violate unary constraints.
// Q5. Why does this instance have no solution?
//     6 courses need 6 distinct rooms but only 5 exist (pigeonhole principle).
// Q6. How does backtracking prove there is no solution?
//     It tries every consistent combination and all branches fail.
// Q7. What is the worst-case complexity?
//     O(d^n) = O(5^6) assignments to check.
// Q8. How can MRV help here?
//     Courses with very few big-enough rooms (e.g. CN) are assigned first, failing earlier.
// Q9. What is constraint propagation?
//     Using constraints to reduce domains of other variables before/while searching.
// Q10. Which global constraint check detects failure immediately?
//     For all-different, if number of variables > number of available values, it fails.
// Q11. How would you handle more courses than rooms in practice?
//     Add more time slots, making the variable value a (room, slot) pair.
// Q12. Is this a satisfaction or optimisation problem?
//     Satisfaction; optimisation would add e.g. minimising empty seats.
// Q13. What is the role of roomOf[] = -1?
//     It marks a course as not yet assigned.
// Q14. Name other real-life CSPs.
//     Timetabling, map colouring, Sudoku, scheduling, crew assignment.
// Q15. What is a solution of a CSP?
//     A complete and consistent assignment of values to all variables.
// Q16. How would you minimise wasted seats?
//     Try rooms in increasing capacity order (best fit) or add a cost and search for the minimum.
