#include <iostream>
#include <string>
using namespace std;

const int N = 7, K = 4;
string state[N] = {"Gujarat", "Rajasthan", "MadhyaPradesh", "Maharashtra", "Goa", "Karnataka", "Telangana"};
string color[K] = {"Red", "Green", "Blue", "Yellow"};
bool adj[N][N];
int col[N];

void border(int a, int b) {
    adj[a][b] = adj[b][a] = true;
}

bool isSafe(int s, int c) {
    for (int o = 0; o < N; o++)
        if (adj[s][o] && col[o] == c) return false;
    return true;
}

bool solve(int s) {
    if (s == N) return true;
    for (int c = 0; c < K; c++) {
        if (isSafe(s, c)) {
            col[s] = c;
            if (solve(s + 1)) return true;
            col[s] = -1;
        }
    }
    return false;
}

int main() {
    border(0, 1); border(0, 2); border(0, 3); border(1, 2); border(2, 3);
    border(3, 4); border(3, 5); border(3, 6); border(4, 5); border(5, 6);

    for (int i = 0; i < N; i++) col[i] = -1;

    if (!solve(0)) {
        cout << "Map cannot be coloured with " << K << " colours\n";
        return 0;
    }

    cout << "Map Colouring :\n";
    for (int i = 0; i < N; i++)
        cout << "  " << state[i] << " -> " << color[col[i]] << "\n";

    cout << "\nCheck : ";
    bool ok = true;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (adj[i][j] && col[i] == col[j]) ok = false;
    cout << (ok ? "No two neighbouring states share a colour\n" : "Invalid\n");
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 7 states.
// Domains    : {Red, Green, Blue, Yellow}.
// Constraints: adjacent states (adj[a][b] = true) must have different colours.
// Borders are stored in a symmetric adjacency matrix. solve() colours states in
// order using backtracking: for state s it tries each colour, isSafe() checks
// that no neighbour already has that colour, and the search continues with the
// next state. If no colour works, it returns false so that the previous state
// changes its colour. The final assignment is printed and verified.
//
// ============================ VIVA QUESTIONS ============================
// Q1. Define map colouring as a CSP.
//     Variables = regions, domain = colours, constraint = neighbours differ.
// Q2. What is the Four Colour Theorem?
//     Any planar map can be coloured with at most four colours.
// Q3. What is the constraint graph here?
//     States are nodes and shared borders are edges.
// Q4. What is the chromatic number?
//     The minimum number of colours needed to colour a graph.
// Q5. Why does isSafe() skip unassigned neighbours?
//     col[] = -1 never equals a real colour, so they never conflict.
// Q6. What is backtracking?
//     Undoing the latest assignment when no consistent value remains.
// Q7. How does forward checking improve this?
//     It removes a colour from neighbours' domains immediately and detects dead ends early.
// Q8. What is MRV and how is it used here?
//     Pick the state with the fewest remaining colours first.
// Q9. What is the degree heuristic?
//     Pick the state with the most uncoloured neighbours (e.g. Maharashtra).
// Q10. What is arc consistency for this problem?
//     For each colour of A there must be a different colour available for neighbour B.
// Q11. Complexity of plain backtracking?
//     O(4^7) in the worst case.
// Q12. Can map colouring be solved with local search?
//     Yes, e.g. min-conflicts heuristic.
// Q13. Is the solution unique?
//     No, colours can be permuted and other valid colourings exist.
// Q14. What is a binary constraint?
//     A constraint involving exactly two variables.
// Q15. Real-life uses of graph colouring?
//     Register allocation, frequency assignment, exam scheduling.
// Q16. What does the final check verify?
//     That every pair of adjacent states has different colours.
