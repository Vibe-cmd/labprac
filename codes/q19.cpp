#include <iostream>
#include <string>
using namespace std;

const int NOP = 7;
string opName[NOP] = {"J1-O1", "J1-O2", "J1-O3", "J2-O1", "J2-O2", "J3-O1", "J3-O2"};
int job[NOP] = {1, 1, 1, 2, 2, 3, 3};
int machine[NOP] = {0, 1, 2, 1, 0, 2, 1};
int duration[NOP] = {3, 2, 2, 2, 4, 3, 1};
int startAt[NOP];
int horizon;

bool isSafe(int op, int t) {
    if (t + duration[op] > horizon) return false;
    if (op > 0 && job[op - 1] == job[op] && t < startAt[op - 1] + duration[op - 1])
        return false;
    for (int o = 0; o < op; o++)
        if (machine[o] == machine[op] &&
            t < startAt[o] + duration[o] && startAt[o] < t + duration[op])
            return false;
    return true;
}

bool solve(int op) {
    if (op == NOP) return true;
    for (int t = 0; t <= horizon; t++) {
        if (isSafe(op, t)) {
            startAt[op] = t;
            if (solve(op + 1)) return true;
        }
    }
    return false;
}

int main() {
    for (horizon = 1; horizon <= 30; horizon++)
        if (solve(0)) break;

    cout << "Job Schedule (minimum makespan = " << horizon << ")\n";
    for (int i = 0; i < NOP; i++)
        cout << "  " << opName[i] << " on M" << machine[i] + 1 << " : start "
             << startAt[i] << ", end " << startAt[i] + duration[i] << "\n";

    cout << "\nGantt chart :\n";
    for (int m = 0; m < 3; m++) {
        cout << "  M" << m + 1 << " | ";
        for (int t = 0; t < horizon; t++) {
            char c = '.';
            for (int i = 0; i < NOP; i++)
                if (machine[i] == m && t >= startAt[i] && t < startAt[i] + duration[i])
                    c = '0' + job[i];
            cout << c;
        }
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 7 job operations (J1 has 3 operations, J2 and J3 have 2).
// Domains    : possible starting times 0 .. horizon - duration.
// Constraints: (1) precedence - an operation starts only after the previous
//              operation of the same job ends,
//              (2) resource - two operations on the same machine must not
//              overlap in time,
//              (3) every operation must finish within the horizon.
// solve() is backtracking search over start times. The main loop increases the
// horizon from 1 upward and stops at the first horizon for which a valid
// schedule exists, so the schedule printed also has the minimum makespan.
// A text Gantt chart shows which job uses each machine at each time unit.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is job-shop scheduling?
//     Scheduling operations of jobs on machines with order and resource constraints.
// Q2. What are the variables and domains here?
//     Operations; their possible start times.
// Q3. What is a precedence constraint?
//     start(next op) >= start(prev op) + duration(prev op) for the same job.
// Q4. What is a resource (disjunctive) constraint?
//     Two operations on the same machine cannot overlap: one must end before the other starts.
// Q5. How is overlap tested?
//     t1 < t2 + d2 and t2 < t1 + d1.
// Q6. What is makespan?
//     The time when the last operation finishes.
// Q7. How does this program find the minimum makespan?
//     It tries horizons 1, 2, 3 ... and stops at the first one with a solution.
// Q8. Why is the domain finite?
//     Start times are integers bounded by the horizon.
// Q9. Complexity of job-shop scheduling?
//     NP-hard in general.
// Q10. What is a Gantt chart?
//     A timeline chart showing which task occupies each machine over time.
// Q11. Why check only the previous operation for precedence?
//     Operations of a job are stored consecutively, so chaining enforces full order.
// Q12. What heuristics are used in practice?
//     Shortest processing time, earliest due date, or metaheuristics like GA/ACO.
// Q13. What happens if no schedule fits the horizon?
//     solve() returns false and the horizon is increased.
// Q14. How could you speed up the search?
//     Compute earliest start times by propagation and prune domains.
// Q15. Difference between flow-shop and job-shop?
//     Flow-shop: all jobs use machines in the same order; job-shop: each job has its own order.
// Q16. Is this a satisfaction or optimisation problem?
//     Both: satisfaction for a fixed horizon, optimisation by minimising the horizon.
