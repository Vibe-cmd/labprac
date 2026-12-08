#include <iostream>
#include <string>
using namespace std;

const int NE = 6, NS = 3;
string emp[NE] = {"Asha", "Ravi", "Meena", "John", "Kiran", "Sara"};
string shiftName[NS] = {"Morning", "Afternoon", "Night"};
bool available[NE][NS] = {
    {1, 1, 0},
    {1, 0, 1},
    {0, 1, 1},
    {1, 1, 0},
    {0, 0, 1},
    {1, 1, 1}
};
int minStaff[NS] = {2, 2, 1};
int shiftOf[NE];
int countIn[NS];

bool canStillMeet(int nextEmp) {
    int need = 0;
    for (int s = 0; s < NS; s++)
        if (countIn[s] < minStaff[s]) need += minStaff[s] - countIn[s];
    return need <= NE - nextEmp;
}

bool solve(int e) {
    if (e == NE) {
        for (int s = 0; s < NS; s++)
            if (countIn[s] < minStaff[s]) return false;
        return true;
    }
    for (int s = 0; s < NS; s++) {
        if (!available[e][s]) continue;
        shiftOf[e] = s;
        countIn[s]++;
        if (canStillMeet(e + 1) && solve(e + 1)) return true;
        countIn[s]--;
        shiftOf[e] = -1;
    }
    return false;
}

int main() {
    for (int i = 0; i < NE; i++) shiftOf[i] = -1;

    if (!solve(0)) {
        cout << "No valid schedule\n";
        return 0;
    }

    cout << "Shift Schedule :\n";
    for (int e = 0; e < NE; e++)
        cout << "  " << emp[e] << " -> " << shiftName[shiftOf[e]] << "\n";

    cout << "\nStaff per shift :\n";
    for (int s = 0; s < NS; s++)
        cout << "  " << shiftName[s] << " : " << countIn[s] << " (minimum " << minStaff[s] << ")\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 6 employees.
// Domains    : the shifts each employee is available for (available[e][s] = 1).
// Constraints: (1) an employee gets only a shift they are available for,
//              (2) every shift has at least minStaff[s] employees.
// solve() assigns shifts one employee at a time (backtracking). countIn[]
// counts employees in each shift. After each assignment canStillMeet() checks
// whether the remaining unassigned employees are enough to fill the remaining
// minimum requirement; if not, that branch is pruned early. When all employees
// are assigned, the minimum staffing is verified. If any check fails, the last
// assignment is undone and the next shift is tried.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the CSP components here?
//     Variables: employees; domains: available shifts; constraints: availability and minimum staffing.
// Q2. How is the availability constraint enforced?
//     Only shifts with available[e][s] = 1 are tried for employee e.
// Q3. What type of constraint is minimum staffing?
//     A global (n-ary) counting constraint on many variables.
// Q4. Why is canStillMeet() used?
//     To prune branches early when the remaining employees cannot fill the gap.
// Q5. Is canStillMeet() a form of constraint propagation?
//     Yes, a simple look-ahead / bound check.
// Q6. What happens on failure?
//     The algorithm backtracks: undoes the last assignment and tries another shift.
// Q7. What is the search space size?
//     At most 3^6 = 729 assignments.
// Q8. What is a complete assignment?
//     Every employee has a shift.
// Q9. What is a consistent assignment?
//     No constraint is violated.
// Q10. How would you add a maximum staff limit per shift?
//     Skip a shift in the loop when countIn[s] already equals the maximum.
// Q11. How would you prefer fair schedules?
//     Add soft constraints/costs and search for the minimum-cost schedule.
// Q12. What heuristic would speed up bigger problems?
//     MRV: assign employees with the fewest available shifts first.
// Q13. Why do countIn values need to be decremented on backtrack?
//     To restore the counts to the state before the failed assignment.
// Q14. What if total employees < total minimum staff?
//     No solution exists; the program prints "No valid schedule".
// Q15. Name another technique to solve CSPs besides backtracking.
//     Local search such as min-conflicts.
// Q16. What does the output show?
//     Each employee's shift and the number of staff in each shift vs minimum.
