#include <iostream>
#include <string>
using namespace std;

const int NC = 6, NR = 5, NS = 2;
string course[NC] = {"AI", "DBMS", "CN", "OS", "ML", "TOC"};
int strength[NC] = {60, 45, 80, 30, 50, 40};
string room[NR] = {"R101", "R102", "R201", "R202", "Hall"};
int capacity[NR] = {50, 40, 65, 35, 100};
int roomOf[NC], slotOf[NC];

bool isSafe(int c, int r, int s) {
    if (capacity[r] < strength[c]) return false;
    for (int o = 0; o < c; o++)
        if (roomOf[o] == r && slotOf[o] == s) return false;
    return true;
}

bool solve(int c) {
    if (c == NC) return true;
    for (int s = 0; s < NS; s++) {
        for (int r = 0; r < NR; r++) {
            if (isSafe(c, r, s)) {
                roomOf[c] = r;
                slotOf[c] = s;
                if (solve(c + 1)) return true;
                roomOf[c] = -1;
                slotOf[c] = -1;
            }
        }
    }
    return false;
}

int main() {
    for (int i = 0; i < NC; i++) {
        roomOf[i] = -1;
        slotOf[i] = -1;
    }

    cout << "Domains after capacity check (each room in each of " << NS << " slots) :\n";
    for (int c = 0; c < NC; c++) {
        cout << "  " << course[c] << " (" << strength[c] << ") : ";
        for (int r = 0; r < NR; r++)
            if (capacity[r] >= strength[c]) cout << room[r] << " ";
        cout << "\n";
    }

    if (solve(0)) {
        cout << "\nValid Allocation :\n";
        for (int s = 0; s < NS; s++) {
            cout << "  Slot " << s + 1 << " :\n";
            for (int c = 0; c < NC; c++)
                if (slotOf[c] == s)
                    cout << "    " << course[c] << " (" << strength[c] << ") -> " << room[roomOf[c]]
                         << " (capacity " << capacity[roomOf[c]] << ")\n";
        }
    } else {
        cout << "\nNo valid allocation exists.\n";
        cout << "Reason : " << NC << " courses but only " << NR * NS
             << " (room, slot) pairs exist, so a room would be shared at the same time.\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 6 courses.
// Domains    : (classroom, time slot) pairs: 5 rooms x 2 slots.
// Constraints: (1) capacity[room] >= strength[course] (unary constraint),
//              (2) no classroom is given to two courses in the same slot
//                  (all-different on the (room, slot) pair).
// With 6 courses and only 5 rooms in a single time period, the pigeonhole
// principle makes the problem unsolvable (set NS = 1 to see the program report
// this). So a second time slot is added (NS = 2), which gives 10 (room, slot)
// values for 6 courses. The program first prints each course's domain after
// removing rooms that are too small (node consistency). Then recursive
// backtracking assigns a room and slot to each course, trying slot 1 first,
// checking both constraints with isSafe(); on failure it undoes the last choice
// and tries the next value. The final allocation is printed slot by slot with
// each room's capacity.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the variables and domains?
//     Variables are courses; domains are (classroom, time slot) pairs.
// Q2. What is a unary constraint here?
//     Room capacity must be at least the course strength.
// Q3. What is the all-different constraint?
//     No two variables may take the same value (no room shared).
// Q4. What is node consistency?
//     Removing values from a domain that violate unary constraints.
// Q5. Why is a second time slot needed?
//     With one slot, 6 courses need 6 distinct rooms but only 5 exist (pigeonhole principle).
// Q6. How does backtracking prove there is no solution when NS = 1?
//     It tries every consistent combination and all branches fail.
// Q7. What is the worst-case complexity?
//     O(d^n) = O(10^6) here, since each course has 5 rooms x 2 slots = 10 values.
// Q8. How can MRV help here?
//     Courses with very few big-enough rooms (e.g. CN) are assigned first, failing earlier.
// Q9. What is constraint propagation?
//     Using constraints to reduce domains of other variables before/while searching.
// Q10. Which global constraint check detects failure immediately?
//     For all-different, if number of variables > number of available values, it fails.
// Q11. How does this program handle more courses than rooms?
//     It adds time slots, so a course's value is a (room, slot) pair (slotOf[] stores the slot).
// Q12. Is this a satisfaction or optimisation problem?
//     Satisfaction; optimisation would add e.g. minimising empty seats.
// Q13. What is the role of roomOf[] = -1 and slotOf[] = -1?
//     They mark a course as not yet assigned.
// Q14. Name other real-life CSPs.
//     Timetabling, map colouring, Sudoku, scheduling, crew assignment.
// Q15. What is a solution of a CSP?
//     A complete and consistent assignment of values to all variables.
// Q16. How would you minimise wasted seats?
//     Try rooms in increasing capacity order (best fit) or add a cost and search for the minimum.
