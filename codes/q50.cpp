#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 9, ANTS = 15, ITER = 80;
const double ALPHA = 1, BETA = 3, RHO = 0.4, Q = 100;
string place[N] = {"Hotel", "Fort", "Museum", "Lake", "Temple", "Zoo", "Garden", "Beach", "Market"};
double dist[N][N] = {
    {0, 12, 10, 19, 8, 15, 20, 25, 6},
    {12, 0, 3, 7, 14, 9, 18, 22, 10},
    {10, 3, 0, 9, 11, 7, 16, 21, 8},
    {19, 7, 9, 0, 17, 6, 11, 15, 16},
    {8, 14, 11, 17, 0, 12, 13, 18, 5},
    {15, 9, 7, 6, 12, 0, 8, 12, 13},
    {20, 18, 16, 11, 13, 8, 0, 6, 17},
    {25, 22, 21, 15, 18, 12, 6, 0, 20},
    {6, 10, 8, 16, 5, 13, 17, 20, 0}
};
double tau[N][N];

double rnd() { return rand() / (double)RAND_MAX; }

int main() {
    srand(time(0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) tau[i][j] = 1.0;

    int best[N];
    double bestL = 1e18;

    for (int it = 1; it <= ITER; it++) {
        int tour[ANTS][N];
        double len[ANTS];
        for (int k = 0; k < ANTS; k++) {
            bool visited[N] = {false};
            tour[k][0] = 0;
            visited[0] = true;
            len[k] = 0;
            for (int s = 1; s < N; s++) {
                int cur = tour[k][s - 1];
                double prob[N], sum = 0;
                for (int j = 0; j < N; j++) {
                    prob[j] = visited[j] ? 0 : pow(tau[cur][j], ALPHA) * pow(1.0 / dist[cur][j], BETA);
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
                tour[k][s] = next;
                visited[next] = true;
                len[k] += dist[cur][next];
            }
            len[k] += dist[tour[k][N - 1]][0];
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
        if (it % 20 == 0) cout << "Iteration " << it << " : shortest tour = " << bestL << " km\n";
    }

    cout << "\nOptimised Tourist Itinerary :\n  ";
    for (int i = 0; i < N; i++) cout << place[best[i]] << " -> ";
    cout << "Hotel\nTotal Distance : " << bestL << " km\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The hotel and 8 attractions are graph nodes and the distance matrix gives the
// road distance between every pair. Pheromone starts at 1 on all edges. Each
// ant starts at the hotel and builds a full itinerary: at each step it chooses
// an unvisited attraction with probability proportional to
// tau^ALPHA x (1/distance)^BETA (roulette wheel), then returns to the hotel.
// After every iteration pheromone evaporates by RHO and each ant deposits
// Q / (tour length) on its edges. Short tours collect more pheromone, guiding
// later ants. The best itinerary found and its total distance are displayed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. Which classic problem is this?
//     The Travelling Salesman Problem (start and end at the hotel).
// Q2. How are the locations represented?
//     As nodes with a symmetric distance matrix between them.
// Q3. What is pheromone-based route selection?
//     Choosing the next place with probability depending on pheromone and distance.
// Q4. What is the heuristic used?
//     1 / distance.
// Q5. What is the formula for pheromone update?
//     tau = (1 - rho)*tau + sum over ants of Q / L_k on used edges.
// Q6. Why must each ant keep a visited list (tabu list)?
//     So each attraction is visited exactly once.
// Q7. What happens with more ants?
//     Better exploration per iteration but more computation.
// Q8. What is the role of rho?
//     Evaporation rate controlling how fast old pheromone fades.
// Q9. Why is beta set higher than alpha here?
//     To give distance more weight early when pheromone has little information.
// Q10. How many possible itineraries are there?
//     8! = 40320 (ignoring direction symmetry).
// Q11. Is the result guaranteed optimal?
//     No, but ACO finds very good tours for small TSPs.
// Q12. What is the tour length computation?
//     Sum of distances between consecutive places plus the return to the hotel.
// Q13. Can ACO handle asymmetric distances?
//     Yes, by keeping separate pheromone for each direction.
// Q14. How is ACO different from GA?
//     ACO builds solutions step by step using pheromone; GA recombines complete solutions.
// Q15. How can visiting hours be included?
//     Penalise tours that arrive outside an attraction's opening time.
// Q16. What does the final output show?
//     The visiting sequence from hotel back to hotel and total distance.
