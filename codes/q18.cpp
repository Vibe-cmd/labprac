#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int NF = 4, NP = 4, NC = 4, MAX_HOURS = 8;
string flight[NF] = {"F101", "F202", "F303", "F404"};
string type[NF] = {"A320", "B737", "A320", "B737"};
int startT[NF] = {6, 7, 11, 13};
int endT[NF] = {9, 11, 14, 17};

string pilot[NP] = {"P1", "P2", "P3", "P4"};
string pilotType[NP] = {"A320", "B737", "A320", "B737"};
bool pilotFree[NP] = {true, true, true, true};
string crew[NC] = {"C1", "C2", "C3", "C4"};
bool crewFree[NC] = {true, true, false, true};

vector<pair<int, int>> domain[NF];
int choice[NF];

bool overlap(int a, int b) {
    return startT[a] < endT[b] && startT[b] < endT[a];
}

bool isSafe(int f, pair<int, int> pc) {
    int pHours = endT[f] - startT[f], cHours = pHours;
    for (int o = 0; o < f; o++) {
        pair<int, int> x = domain[o][choice[o]];
        int len = endT[o] - startT[o];
        if (x.first == pc.first) {
            if (overlap(o, f)) return false;
            pHours += len;
        }
        if (x.second == pc.second) {
            if (overlap(o, f)) return false;
            cHours += len;
        }
    }
    return pHours <= MAX_HOURS && cHours <= MAX_HOURS;
}

bool solve(int f) {
    if (f == NF) return true;
    for (int i = 0; i < (int)domain[f].size(); i++) {
        if (isSafe(f, domain[f][i])) {
            choice[f] = i;
            if (solve(f + 1)) return true;
        }
    }
    return false;
}

int main() {
    for (int f = 0; f < NF; f++) {
        for (int p = 0; p < NP; p++)
            for (int c = 0; c < NC; c++)
                if (pilotType[p] == type[f] && pilotFree[p] && crewFree[c])
                    domain[f].push_back({p, c});
        cout << flight[f] << " (" << type[f] << ", " << startT[f] << ":00-" << endT[f]
             << ":00) domain size = " << domain[f].size() << "\n";
    }

    if (!solve(0)) {
        cout << "No valid crew assignment\n";
        return 0;
    }

    cout << "\nCrew Assignment :\n";
    for (int f = 0; f < NF; f++) {
        pair<int, int> x = domain[f][choice[f]];
        cout << "  " << flight[f] << " -> Pilot " << pilot[x.first] << ", Cabin Crew " << crew[x.second] << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the flights.
// Domains    : eligible (pilot, cabin crew) pairs. A pair is eligible only if
//              the pilot is qualified for the aircraft type and both members
//              are available (qualification + availability constraints are
//              applied while building the domains).
// Constraints: (1) the same pilot or crew member cannot work two overlapping
//              flights, (2) total duty hours of a person <= MAX_HOURS.
// solve() uses backtracking: for flight f it tries each pair in its domain,
// isSafe() compares with all earlier flights for time overlap and adds up duty
// hours, and if safe it moves to the next flight. If no pair fits, control
// returns to the previous flight which tries its next pair.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the variables and domains in crew assignment?
//     Flights; eligible (pilot, cabin crew) combinations.
// Q2. How are qualification constraints handled?
//     Only qualified pilots are placed in a flight's domain (domain filtering).
// Q3. How is availability handled?
//     Unavailable members (e.g. C3) never appear in any domain.
// Q4. How do you check if two flights overlap?
//     start1 < end2 and start2 < end1.
// Q5. How is the duty-hour constraint checked?
//     Sum the hours of all flights assigned to the same person and compare with MAX_HOURS.
// Q6. Why filter domains before searching?
//     Unary constraints are removed upfront, reducing the search space.
// Q7. What is the value of a variable here?
//     A pair of indices (pilot, crew).
// Q8. Which constraints are binary and which are global?
//     Overlap is binary between flights; duty hours is a global sum constraint.
// Q9. What happens when isSafe() fails for every pair?
//     The function returns false and the previous flight is reassigned (backtracking).
// Q10. How can the search be made faster?
//     MRV ordering, forward checking and arc consistency.
// Q11. How would you minimise cost instead of any valid answer?
//     Use branch and bound or optimisation methods over all valid assignments.
// Q12. What is the time complexity?
//     O(d^n) with d = domain size and n = number of flights.
// Q13. Why is pair<int,int> used?
//     To store pilot index and crew index together as one value.
// Q14. What real constraints are ignored in this model?
//     Rest periods, base location, multiple crew per flight, etc.
// Q15. Is this CSP finite?
//     Yes, finite variables and finite domains.
// Q16. What is a solution?
//     Every flight gets a qualified, available, non-conflicting crew pair.
