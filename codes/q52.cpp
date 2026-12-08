#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int R = 8, C = 8, ANTS = 20, ITER = 60, MAXSTEP = 64;
const double ALPHA = 1, BETA = 3, RHO = 0.1, Q = 10;
string grid[R] = {
    "S..#....",
    ".#.#.##.",
    ".#...#..",
    ".####.#.",
    "......#.",
    ".##.#...",
    "..#.#.#.",
    "#.....#G"
};
double tau[R][C];
int pr[ANTS][MAXSTEP], pc[ANTS][MAXSTEP], len[ANTS];
bool reached[ANTS];
int bestR[MAXSTEP], bestC[MAXSTEP], bestLen = 0;

double rnd() { return rand() / (double)RAND_MAX; }

int main() {
    srand(time(0));
    int gr = 7, gc = 7;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) tau[i][j] = 1.0;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

    for (int it = 1; it <= ITER; it++) {
        for (int k = 0; k < ANTS; k++) {
            bool visited[R][C] = {{false}};
            int r = 0, c = 0;
            len[k] = 0;
            pr[k][len[k]] = 0; pc[k][len[k]] = 0; len[k]++;
            visited[0][0] = true;
            while (!(r == gr && c == gc) && len[k] < MAXSTEP) {
                double prob[4], sum = 0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    prob[d] = 0;
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] != '#' && !visited[nr][nc]) {
                        double h = 1.0 / (abs(nr - gr) + abs(nc - gc) + 1);
                        prob[d] = pow(tau[nr][nc], ALPHA) * pow(h, BETA);
                    }
                    sum += prob[d];
                }
                if (sum == 0) break;
                double x = rnd() * sum, acc = 0;
                int pick = -1;
                for (int d = 0; d < 4; d++) {
                    if (prob[d] == 0) continue;
                    pick = d;
                    acc += prob[d];
                    if (acc >= x) break;
                }
                r += dr[pick]; c += dc[pick];
                visited[r][c] = true;
                pr[k][len[k]] = r; pc[k][len[k]] = c; len[k]++;
            }
            reached[k] = (r == gr && c == gc);
            if (reached[k] && (bestLen == 0 || len[k] < bestLen)) {
                bestLen = len[k];
                for (int i = 0; i < len[k]; i++) { bestR[i] = pr[k][i]; bestC[i] = pc[k][i]; }
            }
        }

        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) tau[i][j] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++) {
            if (!reached[k]) continue;
            for (int i = 0; i < len[k]; i++) tau[pr[k][i]][pc[k][i]] += Q / len[k];
        }

        int moves = 0;
        if (bestLen > 0) moves = bestLen - 1;
        if (it % 10 == 0) cout << "Iteration " << it << " : shortest path = " << moves << " moves\n";
    }

    if (bestLen == 0) {
        cout << "No path found\n";
        return 0;
    }
    for (int i = 1; i + 1 < bestLen; i++) grid[bestR[i]][bestC[i]] = '*';
    cout << "\nRobot path (" << bestLen - 1 << " moves) :\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << grid[i][j] << ' ';
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The warehouse is an 8 x 8 grid: '.' free, '#' blocked, S start, G goal.
// Pheromone is stored on each cell (tau[r][c]), starting at 1. Every ant starts
// at S and moves up/down/left/right to free, unvisited cells. The probability
// of a move is tau^ALPHA x eta^BETA where eta = 1 / (Manhattan distance to G + 1),
// so cells closer to the goal are preferred. An ant stops when it reaches G,
// gets stuck, or exceeds the step limit. After each iteration pheromone
// evaporates and each successful ant deposits Q / (path length) on its cells,
// so shorter collision-free paths are reinforced. The shortest path found is
// drawn on the grid with '*'.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is the warehouse represented?
//     As a 2D grid of free ('.') and blocked ('#') cells.
// Q2. Where is pheromone stored?
//     On cells (tau[r][c]); it could also be stored on moves between cells.
// Q3. What heuristic is used?
//     1 / (Manhattan distance to the goal + 1).
// Q4. How are obstacles avoided?
//     Blocked cells get zero probability and are never entered.
// Q5. Why keep a visited array per ant?
//     To prevent loops in the ant's path.
// Q6. What happens when an ant is stuck?
//     It stops and does not deposit pheromone.
// Q7. Why is there a step limit?
//     To stop ants wandering too long.
// Q8. How is pheromone deposited?
//     Q / path length on each cell of a successful path.
// Q9. Why do shorter paths get stronger pheromone?
//     The deposit is inversely proportional to path length.
// Q10. Compare ACO and A* for grid path-finding.
//     A* is exact and faster for static grids; ACO is useful when the environment changes.
// Q11. What does beta = 3 mean?
//     Ants strongly prefer moving toward the goal.
// Q12. What is evaporation rate here?
//     0.1 per iteration (10% of pheromone evaporates).
// Q13. What is a collision-free path?
//     A path that passes only through free cells.
// Q14. How can multiple robots be handled?
//     Add penalties or reservations to avoid two robots in a cell at the same time.
// Q15. What is the output?
//     The path drawn with '*' and the number of moves.
// Q16. What is the role of randomness in ACO?
//     It allows exploration of different paths instead of always choosing the best-looking move.
