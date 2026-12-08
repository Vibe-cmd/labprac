#include <iostream>
#include <cstdlib>
using namespace std;

int n;
int colOf[20];

bool isSafe(int row, int col) {
    for (int r = 0; r < row; r++) {
        if (colOf[r] == col) return false;
        if (abs(colOf[r] - col) == row - r) return false;
    }
    return true;
}

bool solve(int row) {
    if (row == n) return true;
    for (int col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            colOf[row] = col;
            if (solve(row + 1)) return true;
            colOf[row] = -1;
        }
    }
    return false;
}

int main() {
    cout << "Enter N : ";
    cin >> n;
    if (n < 1 || n > 20) {
        cout << "N should be between 1 and 20\n";
        return 0;
    }

    if (!solve(0)) {
        cout << "No solution for N = " << n << "\n";
        return 0;
    }

    cout << "\nSolution (row -> column) : ";
    for (int r = 0; r < n; r++) cout << colOf[r] + 1 << " ";
    cout << "\n\n";
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) cout << (colOf[r] == c ? "Q " : ". ");
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : one variable per row (the queen of row r).
// Domains    : the column numbers 0 .. N-1.
// Constraints: no two queens share a column (colOf[r] != col) and no two share
//              a diagonal (|colOf[r] - col| != row - r). Placing exactly one
//              queen per row already removes row conflicts.
// solve(row) tries every column for the current row. isSafe() checks the new
// queen only against queens in earlier rows. If the position is safe the queen
// is placed and the next row is solved; if no column works the function
// returns false and the previous row moves its queen (backtracking). The final
// board is printed with Q for queens.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is the N-Queens problem?
//     Place N queens on an N x N board so that no two attack each other.
// Q2. How is it formulated as a CSP?
//     Variables = rows, domain = columns, constraints = no shared column or diagonal.
// Q3. Why don't we check rows?
//     Each row gets exactly one queen by design.
// Q4. How is the diagonal condition checked?
//     |c1 - c2| == |r1 - r2| means the queens are on the same diagonal.
// Q5. For which N is there no solution?
//     N = 2 and N = 3.
// Q6. How many solutions does 8-Queens have?
//     92 solutions (12 unique up to symmetry).
// Q7. What is backtracking?
//     Abandoning a partial solution when it cannot lead to a valid full solution.
// Q8. Time complexity of backtracking N-Queens?
//     O(N!) in the worst case.
// Q9. How can forward checking help?
//     Remove attacked columns from future rows' domains and fail early.
// Q10. How can N-Queens be solved for very large N?
//     Using local search such as min-conflicts, which solves a million queens quickly.
// Q11. What is the state space?
//     All partial placements of queens in the first k rows.
// Q12. Why is colOf[row] reset to -1?
//     To mark the row empty after backtracking.
// Q13. Is N-Queens a satisfaction or optimisation problem?
//     A satisfaction problem.
// Q14. How would you print all solutions?
//     Do not return on the first success; count/print at row == N and continue.
// Q15. What is the difference between backtracking and brute force?
//     Brute force checks complete boards; backtracking prunes as soon as a conflict appears.
// Q16. Where is N-Queens used in practice?
//     As a benchmark for CSP/search; similar ideas apply in scheduling and VLSI testing.
