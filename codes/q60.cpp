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
    int pr[R][C], pc[R][C];
    bool open[R][C] = {false}, closed[R][C] = {false};

    pr[sr][sc] = pc[sr][sc] = -1;
    open[sr][sc] = true;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    bool found = false;

    cout << "Visit order : ";
    while (true) {
        int br = -1, bc = -1, bestH = 1e9;
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++)
                if (open[i][j]) {
                    int h = abs(i - gr) + abs(j - gc);
                    if (h < bestH) { bestH = h; br = i; bc = j; }
                }
        if (br == -1) break;

        open[br][bc] = false;
        closed[br][bc] = true;
        cout << "(" << br << "," << bc << ") ";
        if (br == gr && bc == gc) { found = true; break; }

        for (int d = 0; d < 4; d++) {
            int nr = br + dr[d], nc = bc + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] == '1' || closed[nr][nc] || open[nr][nc]) continue;
            pr[nr][nc] = br;
            pc[nr][nc] = bc;
            open[nr][nc] = true;
        }
    }

    if (!found) {
        cout << "\nNo path from S to G\n";
        return 0;
    }

    int len = 1;
    int r = pr[gr][gc], c = pc[gr][gc];
    while (!(r == sr && c == sc)) {
        grid[r][c] = '*';
        len++;
        int tr = pr[r][c];
        c = pc[r][c];
        r = tr;
    }

    cout << "\n\nPath length : " << len << " moves\n\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << grid[i][j] << ' ';
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The warehouse is the same 6 x 6 grid ('0' free, '1' obstacle, S start, G
// goal) with 4-direction moves. Greedy Best First Search keeps an OPEN list of
// discovered cells and always visits the cell whose Manhattan distance h to G
// is smallest; it does not consider how many moves were already made. A
// visited cell goes to CLOSED and its free, undiscovered neighbours are added
// to OPEN with their parent stored. When G is visited, the parent links give
// the path, which is marked with '*' and its length is printed. The path is
// found quickly but is not guaranteed to be the shortest.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Best First Search?
//     An informed search that expands the most promising node according to a heuristic.
// Q2. What evaluation function does Greedy Best First use?
//     f(n) = h(n).
// Q3. Which heuristic is used?
//     Manhattan distance to the goal.
// Q4. Is Best First Search optimal?
//     No, it ignores path cost g(n).
// Q5. Is it complete?
//     Yes on a finite grid with a closed list; it can loop without one.
// Q6. Why is a cell added to OPEN only once?
//     Greedy does not improve path costs, so one parent is enough.
// Q7. When can greedy search take a long detour?
//     When obstacles block the cell that looks closest to the goal (dead ends).
// Q8. Difference between Best First and A*?
//     A* uses g + h and is optimal; Best First uses only h.
// Q9. Time complexity?
//     O(b^m) worst case; with a closed list, at most all cells.
// Q10. What data structure is ideal for OPEN?
//     A priority queue ordered by h(n).
// Q11. How is the path length computed?
//     By counting parent steps from G back to S.
// Q12. What is a heuristic?
//     A rule of thumb that estimates how close a state is to the goal.
// Q13. Why check boundaries?
//     To avoid moving outside the grid.
// Q14. What would happen if h was always 0?
//     The search would become uninformed and expand cells in arbitrary order.
// Q15. Advantage of greedy best first?
//     Usually very fast and memory-light when the heuristic is good.
// Q16. Give a real-life use.
//     Quick route suggestions and game AI where speed matters more than optimality.
