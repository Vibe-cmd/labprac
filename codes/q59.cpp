#include <iostream>
#include <cstdlib>
using namespace std;

const int R = 6, C = 6;
char grid[R][C] = {
    {'S', '0', '0', '1', '0', '0'},
    {'0', '1', '0', '1', '0', '0'},
    {'0', '1', '0', '0', '0', '1'},
    {'0', '0', '0', '1', '0', '0'},
    {'1', '1', '0', '1', '1', '0'},
    {'0', '0', '0', '0', '0', 'G'}
};

int main() {
    int sr = 0, sc = 0, gr = 5, gc = 5;
    int g[R][C], pr[R][C], pc[R][C];
    bool open[R][C] = {false}, closed[R][C] = {false};
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) g[i][j] = 1e9;

    g[sr][sc] = 0;
    pr[sr][sc] = pc[sr][sc] = -1;
    open[sr][sc] = true;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    bool found = false;

    cout << "Expansion order : ";
    while (true) {
        int br = -1, bc = -1, bestF = 1e9;
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++)
                if (open[i][j]) {
                    int f = g[i][j] + abs(i - gr) + abs(j - gc);
                    if (f < bestF) { bestF = f; br = i; bc = j; }
                }
        if (br == -1) break;

        open[br][bc] = false;
        closed[br][bc] = true;
        cout << "(" << br << "," << bc << ") ";
        if (br == gr && bc == gc) { found = true; break; }

        for (int d = 0; d < 4; d++) {
            int nr = br + dr[d], nc = bc + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] == '1' || closed[nr][nc]) continue;
            if (g[br][bc] + 1 < g[nr][nc]) {
                g[nr][nc] = g[br][bc] + 1;
                pr[nr][nc] = br;
                pc[nr][nc] = bc;
                open[nr][nc] = true;
            }
        }
    }

    if (!found) {
        cout << "\nNo path from S to G\n";
        return 0;
    }

    int r = pr[gr][gc], c = pc[gr][gc];
    while (!(r == sr && c == sc)) {
        grid[r][c] = '*';
        int tr = pr[r][c];
        c = pc[r][c];
        r = tr;
    }

    cout << "\n\nPath length : " << g[gr][gc] << " moves\n\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << grid[i][j] << ' ';
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The 6 x 6 warehouse grid uses '0' for free cells, '1' for obstacles, S for
// start and G for goal. The robot moves up, down, left or right with cost 1.
// A* stores g (moves from S) for every cell and uses the Manhattan distance to
// G as heuristic h. At each step the OPEN cell with least f = g + h is
// expanded and placed in CLOSED; each free neighbour inside the grid gets
// g + 1 if this is shorter, and its parent cell is remembered in pr/pc.
// When G is expanded, the parent links are followed back to S and the cells on
// the path are marked '*'. The expansion order and the final grid are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What do S, G, 0 and 1 represent?
//     Start, goal, free cell and obstacle.
// Q2. What heuristic is used?
//     Manhattan distance |r1 - r2| + |c1 - c2|.
// Q3. Why is it admissible?
//     With 4-direction unit moves, no path can be shorter than the Manhattan distance.
// Q4. What is f(n)?
//     f(n) = g(n) + h(n): moves made so far + estimated moves remaining.
// Q5. What is the path cost of each move?
//     1.
// Q6. How are obstacles avoided?
//     Cells with '1' are never generated as successors.
// Q7. What is the role of the closed list?
//     Prevents expanding the same cell twice.
// Q8. How is the path reconstructed?
//     Using the parent arrays pr and pc from G back to S.
// Q9. What will A* return if G is unreachable?
//     It empties the open list and reports no path.
// Q10. Is A* optimal on this grid?
//     Yes, because Manhattan distance is admissible and consistent.
// Q11. Compare A* and Best First Search on this grid.
//     A* gives the shortest path; Best First may be faster but not shortest.
// Q12. What is the maximum number of states?
//     36 cells (minus obstacles).
// Q13. What is the branching factor?
//     At most 4.
// Q14. What change is needed for 8-direction movement?
//     Add diagonal moves and use diagonal (octile/Chebyshev) distance.
// Q15. Why is abs() used?
//     Distance must be non-negative regardless of direction.
// Q16. Where is grid-based A* used?
//     Warehouse robots, video games, autonomous vehicle path planning.
