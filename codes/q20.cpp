#include <iostream>
#include <string>
using namespace std;

const int NL = 10, NV = 5;
string loc[NL] = {"L1", "L2", "L3", "L4", "L5", "L6", "L7", "L8", "L9", "L10"};
int demand[NL] = {20, 15, 30, 10, 25, 20, 15, 10, 30, 25};
string window[NL] = {"Morning", "Any", "Evening", "Morning", "Any", "Evening", "Morning", "Any", "Any", "Evening"};

string vehicle[NV] = {"V1", "V2", "V3", "V4", "V5"};
int capacity[NV] = {50, 40, 60, 45, 55};
string shift[NV] = {"Morning", "Morning", "Evening", "Evening", "Any"};

int vehOf[NL];
int load[NV];

bool timeOk(int l, int v) {
    return window[l] == "Any" || shift[v] == "Any" || window[l] == shift[v];
}

bool solve(int l) {
    if (l == NL) return true;
    for (int v = 0; v < NV; v++) {
        if (timeOk(l, v) && load[v] + demand[l] <= capacity[v]) {
            vehOf[l] = v;
            load[v] += demand[l];
            if (solve(l + 1)) return true;
            load[v] -= demand[l];
            vehOf[l] = -1;
        }
    }
    return false;
}

int main() {
    for (int i = 0; i < NL; i++) vehOf[i] = -1;

    if (!solve(0)) {
        cout << "No valid assignment\n";
        return 0;
    }

    cout << "Delivery Assignment :\n";
    for (int l = 0; l < NL; l++)
        cout << "  " << loc[l] << " (" << demand[l] << " kg, " << window[l] << ") -> "
             << vehicle[vehOf[l]] << " (" << shift[vehOf[l]] << ")\n";

    cout << "\nVehicle loads :\n";
    for (int v = 0; v < NV; v++)
        cout << "  " << vehicle[v] << " : " << load[v] << " / " << capacity[v] << " kg\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 10 delivery locations.
// Domains    : the 5 vehicles.
// Constraints: (1) capacity - total demand of locations assigned to a vehicle
//              must not exceed its capacity,
//              (2) time restriction - a location with a Morning/Evening window
//              can only be served by a vehicle working in that shift (or "Any").
// solve() assigns vehicles to locations one by one with backtracking. load[]
// keeps the current load of every vehicle; it is increased on assignment and
// decreased when the program backtracks. When all 10 locations are assigned,
// the assignment and each vehicle's load are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the variables, domains and constraints?
//     Locations; vehicles; capacity and time-window constraints.
// Q2. How is the capacity constraint checked?
//     load[v] + demand[l] <= capacity[v] before assigning.
// Q3. How is the time restriction checked?
//     timeOk(): windows match or one of them is "Any".
// Q4. Is the capacity constraint binary?
//     No, it is a global (sum) constraint over all locations assigned to a vehicle.
// Q5. Why is load[] decreased on backtracking?
//     To undo the effect of the failed assignment.
// Q6. What is the search space size?
//     5^10 possible assignments in the worst case.
// Q7. What is this problem similar to?
//     Bin packing / vehicle routing with time windows (VRPTW).
// Q8. How can you reduce the search?
//     Assign large-demand or restricted locations first (MRV / degree heuristic).
// Q9. Does this give the optimal route?
//     No, it gives a valid assignment; routing order and cost are not optimised.
// Q10. What if total demand exceeds total capacity?
//     The CSP has no solution.
// Q11. What is a unary constraint in this problem?
//     The time window, which restricts each location's own domain.
// Q12. How would you balance vehicle loads?
//     Add an objective (minimise max load) and use optimisation search.
// Q13. What is the role of vehOf[l] = -1?
//     It marks a location as unassigned.
// Q14. Can local search solve this?
//     Yes, e.g. min-conflicts or metaheuristics (GA/ACO) for large instances.
// Q15. What is a consistent partial assignment?
//     An assignment of some variables that violates no constraint.
// Q16. Why are constraints checked during search and not only at the end?
//     Early checking prunes invalid branches and saves time.
