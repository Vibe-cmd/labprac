#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 11, ANTS = 20, ITER = 100;
const double ALPHA = 1, BETA = 3, RHO = 0.5, Q = 100;
double px[N] = {50, 20, 80, 10, 60, 90, 30, 70, 40, 15, 85};
double py[N] = {50, 80, 85, 40, 10, 50, 20, 60, 95, 10, 15};
double dist[N][N], tau[N][N];

double rnd() { return rand() / (double)RAND_MAX; }

double tourLength(int t[]) {
    double L = 0;
    for (int i = 0; i < N; i++) L += dist[t[i]][t[(i + 1) % N]];
    return L;
}

int main() {
    srand(time(0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            dist[i][j] = sqrt((px[i] - px[j]) * (px[i] - px[j]) + (py[i] - py[j]) * (py[i] - py[j]));
            tau[i][j] = 1.0;
        }

    int best[N];
    double bestL = 1e18;

    for (int it = 1; it <= ITER; it++) {
        int tour[ANTS][N];
        double len[ANTS];

        for (int k = 0; k < ANTS; k++) {
            bool visited[N] = {false};
            tour[k][0] = 0;
            visited[0] = true;
            for (int step = 1; step < N; step++) {
                int cur = tour[k][step - 1];
                double prob[N], sum = 0;
                for (int j = 0; j < N; j++) {
                    if (visited[j]) prob[j] = 0;
                    else prob[j] = pow(tau[cur][j], ALPHA) * pow(1.0 / dist[cur][j], BETA);
                    sum += prob[j];
                }
                double r = rnd() * sum, acc = 0;
                int next = -1;
                for (int j = 0; j < N; j++) {
                    if (visited[j]) continue;
                    next = j;
                    acc += prob[j];
                    if (acc >= r) break;
                }
                tour[k][step] = next;
                visited[next] = true;
            }
            len[k] = tourLength(tour[k]);
            if (len[k] < bestL) {
                bestL = len[k];
                for (int i = 0; i < N; i++) best[i] = tour[k][i];
            }
        }

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) tau[i][j] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++)
            for (int i = 0; i < N; i++) {
                int a = tour[k][i], b = tour[k][(i + 1) % N];
                tau[a][b] += Q / len[k];
                tau[b][a] += Q / len[k];
            }

        if (it % 10 == 0 || it == 1) {
            cout << "Iter " << it << "\t" << (int)bestL << "\t";
            for (int b = 0; b < (int)(bestL / 10); b++) cout << '#';
            cout << "\n";
        }
    }

    cout << "\nShortest Delivery Route : ";
    for (int i = 0; i < N; i++) {
        if (best[i] == 0) cout << "Warehouse -> ";
        else cout << "C" << best[i] << " -> ";
    }
    cout << "Warehouse\nMinimum Total Distance : " << bestL << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Node 0 is the warehouse, nodes 1-10 are customers; the distance matrix is
// built from their coordinates. Pheromone tau on every edge starts at 1.
// In each iteration every ant starts at the warehouse and builds a complete
// tour: from the current node it chooses an unvisited node j with probability
//   p(j) = tau^ALPHA x (1/d)^BETA / sum over unvisited nodes
// (roulette-wheel selection), where 1/d is the heuristic (closer is better).
// After all ants finish, pheromone evaporates (tau = (1 - RHO) x tau) and each
// ant deposits Q / L on the edges of its tour, so shorter tours get more
// pheromone and attract more ants next time. The best tour so far is stored,
// its length is printed every 10 iterations as a '#' bar (text plot), and the
// optimal route with its distance is shown at the end.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Ant Colony Optimisation?
//     A metaheuristic inspired by ants laying pheromone to find short paths to food.
// Q2. What is pheromone (tau)?
//     A value on each edge representing learned desirability of that edge.
// Q3. What is heuristic information (eta)?
//     Problem knowledge, here 1/distance: shorter edges are more attractive.
// Q4. Write the transition probability formula.
//     p_ij = tau_ij^alpha * eta_ij^beta / sum_k (tau_ik^alpha * eta_ik^beta).
// Q5. What do alpha and beta control?
//     Relative importance of pheromone (alpha) vs heuristic (beta).
// Q6. What is evaporation and why is it needed?
//     tau = (1 - rho)*tau; it forgets bad paths and avoids early convergence.
// Q7. How much pheromone does an ant deposit?
//     Q / L_k on each edge of its tour, where L_k is its tour length.
// Q8. Why do shorter tours get more pheromone?
//     Q / L is larger when L is small.
// Q9. What is roulette-wheel selection?
//     Choosing an option with probability proportional to its weight.
// Q10. How are cities not repeated in a tour?
//     The visited array gives probability 0 to visited cities.
// Q11. What happens if rho is very high?
//     Pheromone is forgotten quickly; the search becomes more random.
// Q12. What happens if beta = 0?
//     Ants ignore distance and rely only on pheromone.
// Q13. Who proposed ACO?
//     Marco Dorigo, 1992 (Ant System).
// Q14. Does ACO guarantee the optimal tour?
//     No, but it usually finds near-optimal tours.
// Q15. What is the role of positive feedback in ACO?
//     Good edges get more pheromone, attracting more ants (reinforcement).
// Q16. How is the improvement plotted?
//     Best distance printed with a '#' bar every 10 iterations.
// Q17. Name ACO variants.
//     Ant Colony System (ACS), Max-Min Ant System (MMAS), Elitist Ant System.
