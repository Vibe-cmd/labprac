#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 8, SRC = 0, DST = 7, ANTS = 15, ITER = 50;
const double ALPHA = 1, BETA = 2, RHO = 0.1, Q = 10;
string name[N] = {"Hospital", "I1", "I2", "I3", "I4", "I5", "I6", "Emergency"};
double tmin[N][N], tau[N][N];

double rnd() { return rand() / (double)RAND_MAX; }

void road(int u, int v, double t) { tmin[u][v] = tmin[v][u] = t; }

int main() {
    srand(time(0));
    road(0, 1, 4); road(0, 2, 3); road(1, 3, 5); road(2, 3, 4); road(2, 4, 7);
    road(3, 5, 3); road(4, 5, 2); road(3, 6, 6); road(5, 7, 4); road(6, 7, 2); road(1, 6, 9);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) tau[i][j] = 1.0;

    int best[N], bestLen = 0;
    double bestT = 1e18;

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
                    if (tmin[cur][j] > 0 && !visited[j])
                        prob[j] = pow(tau[cur][j], ALPHA) * pow(1.0 / tmin[cur][j], BETA);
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
                total[k] += tmin[cur][next];
                visited[next] = true;
                path[k][len[k]++] = next;
                cur = next;
            }
            reached[k] = (cur == DST);
            if (reached[k] && total[k] < bestT) {
                bestT = total[k];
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
        if (it % 10 == 0) cout << "Iteration " << it << " : best time = " << bestT << " min\n";
    }

    cout << "\nOptimised Ambulance Route : ";
    for (int i = 0; i < bestLen; i++) {
        cout << name[best[i]];
        if (i + 1 < bestLen) cout << " -> ";
    }
    cout << "\nEstimated Travelling Time : " << bestT << " minutes\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Intersections are graph nodes and roads have travelling times (tmin). All
// pheromone values start at 1. In each iteration every ant starts at the
// hospital and repeatedly picks the next unvisited, connected intersection with
// probability proportional to tau^ALPHA x (1/time)^BETA, using roulette-wheel
// selection, until it reaches the emergency location (ants stuck in a dead end
// are discarded). After all ants move, pheromone evaporates by RHO and every
// successful ant deposits Q / (its total time) on the roads it used, so faster
// routes are reinforced. The best (minimum-time) route found and its estimated
// travelling time are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is the road network represented?
//     As a weighted graph: nodes = intersections, weights = travelling times.
// Q2. What heuristic is used?
//     eta = 1 / travelling time of the road.
// Q3. How does an ant choose the next intersection?
//     Probability proportional to tau^alpha x eta^beta among unvisited neighbours.
// Q4. Why can an ant fail?
//     It may reach a dead end where all neighbours are visited.
// Q5. How is pheromone updated?
//     Evaporate all edges by rho, then add Q / T_k on each edge of ant k's path.
// Q6. Why does evaporation help?
//     It reduces pheromone on unused, poor roads and prevents stagnation.
// Q7. What is stagnation?
//     All ants follow the same path and no new paths are explored.
// Q8. What does Q represent?
//     A constant controlling the amount of pheromone deposited.
// Q9. Why are visited nodes excluded?
//     To avoid loops in the route.
// Q10. Which exact algorithm could solve this?
//     Dijkstra's algorithm.
// Q11. Advantage of ACO for ambulances?
//     It adapts well when road times change (dynamic traffic) by updating pheromones.
// Q12. What are the ACO parameters here?
//     alpha = 1, beta = 2, rho = 0.1, Q = 10, 15 ants, 50 iterations.
// Q13. What is the role of beta?
//     Greater beta makes ants prefer faster roads greedily.
// Q14. What is the output?
//     The minimum-time route and its estimated travelling time.
// Q15. What is stigmergy?
//     Indirect communication through changes in the environment (pheromone).
// Q16. How would you handle one-way roads?
//     Store only tmin[u][v] for the allowed direction (directed graph).
