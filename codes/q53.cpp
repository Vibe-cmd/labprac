#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 9, SRC = 0, DST = 8, ANTS = 20, ITER = 60;
const double ALPHA = 1, BETA = 1, RHO = 0.1, Q = 100, BATTERY = 30, KWH_PER_KM = 0.2;
string name[N] = {"Start", "A", "CS1", "B", "C", "CS2", "D", "E", "Destination"};
bool charger[N] = {false, false, true, false, false, true, false, false, false};
double dist[N][N], tau[N][N];

double rnd() { return rand() / (double)RAND_MAX; }

void road(int u, int v, double d) { dist[u][v] = dist[v][u] = d; }

int main() {
    srand(time(0));
    road(0, 1, 60); road(0, 2, 90); road(1, 2, 40); road(1, 3, 110); road(2, 3, 70);
    road(2, 4, 100); road(3, 5, 50); road(4, 5, 60); road(3, 6, 150); road(5, 6, 80);
    road(5, 7, 120); road(6, 8, 60); road(7, 8, 60); road(4, 7, 140);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) tau[i][j] = 1.0;

    int best[N], bestLen = 0;
    double bestD = 1e18;

    for (int it = 1; it <= ITER; it++) {
        int path[ANTS][N], len[ANTS];
        double total[ANTS];
        bool reached[ANTS];

        for (int k = 0; k < ANTS; k++) {
            bool visited[N] = {false};
            int cur = SRC;
            double battery = BATTERY;
            len[k] = 0;
            path[k][len[k]++] = SRC;
            visited[SRC] = true;
            total[k] = 0;
            while (cur != DST) {
                double prob[N], sum = 0;
                for (int j = 0; j < N; j++) {
                    bool ok = dist[cur][j] > 0 && !visited[j] && dist[cur][j] * KWH_PER_KM <= battery;
                    if (ok) prob[j] = pow(tau[cur][j], ALPHA) * pow(1.0 / dist[cur][j], BETA);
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
                battery -= dist[cur][next] * KWH_PER_KM;
                total[k] += dist[cur][next];
                if (charger[next]) battery = BATTERY;
                visited[next] = true;
                path[k][len[k]++] = next;
                cur = next;
            }
            reached[k] = (cur == DST);
            if (reached[k] && total[k] < bestD) {
                bestD = total[k];
                bestLen = len[k];
                for (int i = 0; i < len[k]; i++) best[i] = path[k][i];
            }
        }

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) tau[i][j] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++) {
            if (!reached[k]) continue;
            for (int i = 0; i + 1 < len[k]; i++) {
                tau[path[k][i]][path[k][i + 1]] += Q / total[k];
                tau[path[k][i + 1]][path[k][i]] += Q / total[k];
            }
        }
        if (it % 10 == 0) cout << "Iteration " << it << " : best distance = " << bestD << " km\n";
    }

    if (bestLen == 0) {
        cout << "No feasible route with this battery\n";
        return 0;
    }
    cout << "\nOptimised EV Route :\n";
    double battery = BATTERY;
    for (int i = 0; i < bestLen; i++) {
        if (i > 0) battery -= dist[best[i - 1]][best[i]] * KWH_PER_KM;
        cout << "  " << name[best[i]] << " (battery " << battery << " kWh)";
        if (charger[best[i]]) {
            battery = BATTERY;
            cout << " -> charged to " << BATTERY << " kWh";
        }
        cout << "\n";
    }
    cout << "Total Distance : " << bestD << " km\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Locations and charging stations (CS1, CS2) are graph nodes; edges are roads
// with distances. The EV has a 30 kWh battery and uses 0.2 kWh per km. Each
// ant starts with a full battery and may only take a road whose energy
// (distance x 0.2) is not more than its remaining battery, so every route an
// ant builds is battery-feasible. Reaching a charging station refills the
// battery. The next node is chosen by roulette wheel with probability
// tau^ALPHA x (1/distance)^BETA. Ants that cannot continue are dropped. After
// each iteration pheromone evaporates and successful ants deposit Q / distance
// on their roads. The best feasible route is printed with the battery level at
// each stop and where it charges.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How are charging stations modelled?
//     As special nodes where the battery is reset to full capacity.
// Q2. How is the battery constraint enforced?
//     An ant can only use a road if its energy need is within the remaining battery.
// Q3. What is the objective?
//     Minimise total travelling distance while staying battery-feasible.
// Q4. What is the energy consumption model?
//     Energy = distance x 0.2 kWh/km.
// Q5. Why might the shortest road path be infeasible?
//     It may contain a long stretch exceeding the battery range without a charger.
// Q6. What is the heuristic used?
//     1 / distance.
// Q7. How is pheromone updated?
//     Evaporation by rho, then deposit Q / route length on used roads.
// Q8. What happens to ants with empty options?
//     They are discarded and do not deposit pheromone.
// Q9. What is range anxiety?
//     Fear that an EV will run out of charge before reaching a charger.
// Q10. How would you include charging time?
//     Add charging time to the cost and deposit pheromone based on total time.
// Q11. Why is ACO suitable here?
//     It naturally builds routes step by step while checking constraints like battery.
// Q12. What is a feasible solution?
//     A route from start to destination where battery never goes below zero.
// Q13. What is the role of the visited array?
//     It prevents loops in the route.
// Q14. How would you handle partial charging?
//     Make the charge amount a decision and add its time/cost to the objective.
// Q15. What does the output show?
//     Each stop with battery level, charging events and total distance.
// Q16. How could elevation be included?
//     Make energy per road depend on slope; uphill roads use more energy.
