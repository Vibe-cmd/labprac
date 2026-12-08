#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 10, SRC = 0, DST = 9, ANTS = 20, ITER = 60;
const double ALPHA = 1, BETA = 1, RHO = 0.1, Q = 5;
double cost[N][N], tau[N][N];

double rnd() { return rand() / (double)RAND_MAX; }

void link(int u, int v, double c) { cost[u][v] = cost[v][u] = c; }

int main() {
    srand(time(0));
    link(0, 1, 4); link(0, 2, 2); link(1, 3, 5); link(2, 3, 8); link(2, 4, 10);
    link(3, 5, 2); link(4, 5, 3); link(3, 6, 6); link(5, 7, 4); link(6, 8, 3);
    link(7, 9, 5); link(8, 9, 2); link(4, 7, 7); link(1, 6, 9);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) tau[i][j] = 1.0;

    int best[N], bestLen = 0;
    double bestC = 1e18;

    for (int it = 1; it <= ITER; it++) {
        int path[ANTS][N], len[ANTS];
        double total[ANTS];
        bool reached[ANTS];

        for (int k = 0; k < ANTS; k++) {
            bool visited[N] = {false};
            int cur = SRC;
            len[k] = 0;
            path[k][len[k]++] = SRC;
            visited[SRC] = true;
            total[k] = 0;
            while (cur != DST) {
                double prob[N], sum = 0;
                for (int j = 0; j < N; j++) {
                    if (cost[cur][j] > 0 && !visited[j])
                        prob[j] = pow(tau[cur][j], ALPHA) * pow(1.0 / cost[cur][j], BETA);
                    else prob[j] = 0;
                    sum += prob[j];
                }
                if (sum == 0) break;
                double r = rnd() * sum, acc = 0;
                int next = -1;
                for (int j = 0; j < N; j++) {
                    if (prob[j] == 0) continue;
                    next = j;
                    acc += prob[j];
                    if (acc >= r) break;
                }
                total[k] += cost[cur][next];
                visited[next] = true;
                path[k][len[k]++] = next;
                cur = next;
            }
            reached[k] = (cur == DST);
            if (reached[k] && total[k] < bestC) {
                bestC = total[k];
                bestLen = len[k];
                for (int i = 0; i < len[k]; i++) best[i] = path[k][i];
            }
        }

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) tau[i][j] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++) {
            if (!reached[k]) continue;
            for (int i = 0; i + 1 < len[k]; i++) {
                int a = path[k][i], b = path[k][i + 1];
                tau[a][b] += Q / total[k];
                tau[b][a] += Q / total[k];
            }
        }
        if (it % 10 == 0) cout << "Iteration " << it << " : best cost = " << bestC << "\n";
    }

    cout << "\nOptimised Network Path : ";
    for (int i = 0; i < bestLen; i++) {
        cout << "R" << best[i];
        if (i + 1 < bestLen) cout << " -> ";
    }
    cout << "\nTotal Routing Cost : " << bestC << "\n";

    cout << "\nPheromone on links of best path : ";
    for (int i = 0; i + 1 < bestLen; i++) cout << tau[best[i]][best[i + 1]] << " ";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Ten routers are nodes; cost[u][v] is the link cost (0 means no link). All
// links start with pheromone 1. The heuristic is 1/cost, so cheaper links are
// more attractive. Each ant starts at the source router and repeatedly moves to
// an unvisited neighbouring router using roulette-wheel selection with
// probability tau^ALPHA x (1/cost)^BETA, until it reaches the destination
// (ants that get stuck are ignored). Pheromone then evaporates and every ant
// that reached the destination deposits Q / (its path cost) on the links it
// used; cheaper paths therefore become stronger. The minimum-cost path found,
// its cost and the pheromone on its links are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How are routers and links represented?
//     Routers are graph nodes; links are weighted edges with costs.
// Q2. What is the heuristic information?
//     eta = 1 / link cost.
// Q3. How does ant-based route selection work?
//     At each router the next hop is chosen randomly with probability based on pheromone and heuristic.
// Q4. Which paths get more pheromone?
//     Successful paths with low total cost (deposit = Q / cost).
// Q5. What is the role of evaporation?
//     Prevents pheromone from growing forever and lets the colony forget bad paths.
// Q6. Name a real ACO-based routing algorithm.
//     AntNet (for packet-switched networks).
// Q7. Why is ACO useful for networks?
//     It is distributed and adapts automatically to changing link costs.
// Q8. What happens if alpha is too large?
//     Ants follow strong pheromone trails too early (premature convergence).
// Q9. Why ignore ants that get stuck?
//     They did not produce a valid path, so they should not deposit pheromone.
// Q10. What is the difference between ACO and Dijkstra?
//     Dijkstra is exact and deterministic; ACO is probabilistic and adaptive.
// Q11. What does the pheromone on the best path show?
//     It is high, showing the colony has converged on that path.
// Q12. How do you compute total routing cost?
//     Sum of link costs along the path.
// Q13. What is a probabilistic transition rule?
//     A rule giving the probability of moving from one node to each neighbour.
// Q14. How would delay be included?
//     Use eta = 1 / (cost + k*delay) and deposit based on the combined metric.
// Q15. What is the number of ants and iterations?
//     20 ants and 60 iterations.
// Q16. What is the initial pheromone value?
//     1.0 on every link.
