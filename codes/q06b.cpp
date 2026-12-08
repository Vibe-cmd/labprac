#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int R = 6, C = 6;
string grid[R] = {
    "S..#..",
    ".#.#..",
    ".#...#",
    "...#..",
    "#.#...",
    "...#.G"
};

int main() {
    int sr = 0, sc = 0, gr = 5, gc = 5;
    int g[R][C], pr[R][C], pc[R][C];
    bool open[R][C] = {false}, closed[R][C] = {false};
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { g[i][j] = 1e9; pr[i][j] = -1; pc[i][j] = -1; }

    g[sr][sc] = 0;
    open[sr][sc] = true;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int iter = 1;
    bool found = false;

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
        cout << "Iteration " << iter++ << " : Expand (" << br << "," << bc << ") f=" << bestF << "\n";
        if (br == gr && bc == gc) { found = true; break; }

        for (int d = 0; d < 4; d++) {
            int nr = br + dr[d], nc = bc + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] == '#' || closed[nr][nc]) continue;
            if (g[br][bc] + 1 < g[nr][nc]) {
                g[nr][nc] = g[br][bc] + 1;
                pr[nr][nc] = br;
                pc[nr][nc] = bc;
                open[nr][nc] = true;
            }
        }

        cout << "  OPEN   : ";
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++)
                if (open[i][j]) cout << "(" << i << "," << j << ") ";
        cout << "\n  CLOSED : ";
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++)
                if (closed[i][j]) cout << "(" << i << "," << j << ") ";
        cout << "\n";
    }

    if (!found) {
        cout << "No collision-free path\n";
        return 0;
    }

    int r = pr[gr][gc], c = pc[gr][gc];
    while (!(r == sr && c == sc)) {
        grid[r][c] = '*';
        int tr = pr[r][c], tc = pc[r][c];
        r = tr; c = tc;
    }

    cout << "\nOptimal path (length " << g[gr][gc] << "):\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << grid[i][j] << ' ';
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The warehouse floor is a 6 x 6 grid: '.' is a free cell, '#' is an obstacle
// (rack), S is the robot and G is the target storage location. The robot can
// move up, down, left and right with cost 1 per move. A* uses the Manhattan
// distance |r - gr| + |c - gc| as h, which is admissible for 4-way movement.
// In every iteration the OPEN cell with minimum f = g + h is expanded and moved
// to CLOSED; its free, non-closed neighbours get g + 1 if that is better, and
// their parent cell is stored in pr[][] and pc[][]. OPEN and CLOSED lists are
// printed each iteration. Finally the parent links are followed back from G and
// the path cells are marked '*' on the grid.
//
// ============================ VIVA QUESTIONS ============================
// Q1. Why is Manhattan distance used as heuristic?
//     With only 4-direction moves, it is the minimum number of moves ignoring obstacles.
// Q2. Is Manhattan distance admissible here?
//     Yes, obstacles can only increase the real distance.
// Q3. When would you use Euclidean or diagonal distance?
//     Euclidean for any-angle motion; diagonal (Chebyshev/octile) for 8-way moves.
// Q4. What is the cost of each move?
//     1 (uniform step cost).
// Q5. How are obstacles handled?
//     Cells with '#' are never added to OPEN.
// Q6. What do pr[][] and pc[][] store?
//     The row and column of the parent cell, used to rebuild the path.
// Q7. Why do we check grid boundaries?
//     To avoid accessing cells outside the array.
// Q8. What does "collision-free path" mean?
//     A path that never passes through an obstacle cell.
// Q9. What if the goal is completely blocked?
//     OPEN becomes empty and the program reports no path.
// Q10. How does A* differ from BFS on this grid?
//     BFS expands in all directions equally; A* is guided toward the goal by h.
// Q11. What would happen if h = 0?
//     A* behaves like Dijkstra / BFS (uniform cost search).
// Q12. What is f for the start cell?
//     f = 0 + Manhattan distance from S to G.
// Q13. Can there be multiple optimal paths?
//     Yes; tie-breaking decides which one is returned.
// Q14. What is the state space here?
//     All free cells of the grid; each is a state.
// Q15. Name other path-finding algorithms used by robots.
//     Dijkstra, D*, RRT, Theta*, Jump Point Search.
// Q16. How would you allow diagonal moves?
//     Add 4 diagonal directions with cost sqrt(2) and use octile distance.
