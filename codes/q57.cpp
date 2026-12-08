#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NL = 10, AREA = 20, ANTS = 15, ITER = 40;
const double RHO = 0.2;
int tx[NL] = {3, 10, 17, 4, 11, 16, 2, 9, 15, 10};
int ty[NL] = {3, 2, 4, 10, 9, 11, 16, 17, 16, 13};
int radius[NL] = {5, 4, 5, 5, 6, 5, 5, 4, 5, 3};
double instCost[NL] = {8, 6, 8, 7, 10, 8, 7, 6, 8, 4};
double tau[NL][2];

double rnd() { return rand() / (double)RAND_MAX; }

double coverage(int sel[]) {
    int covered = 0;
    for (int x = 0; x < AREA; x++)
        for (int y = 0; y < AREA; y++)
            for (int i = 0; i < NL; i++)
                if (sel[i] && (x - tx[i]) * (x - tx[i]) + (y - ty[i]) * (y - ty[i]) <= radius[i] * radius[i]) {
                    covered++;
                    break;
                }
    return 100.0 * covered / (AREA * AREA);
}

double fitness(int sel[]) {
    double cost = 0;
    for (int i = 0; i < NL; i++) cost += sel[i] * instCost[i];
    return coverage(sel) - 0.8 * cost;
}

int main() {
    srand(time(0));
    double eta[NL];
    for (int i = 0; i < NL; i++) {
        tau[i][0] = tau[i][1] = 1.0;
        eta[i] = (3.14 * radius[i] * radius[i]) / instCost[i] / 10;
    }

    int best[NL] = {0};
    double bestF = -1e9;
    for (int it = 1; it <= ITER; it++) {
        int sel[ANTS][NL];
        double f[ANTS];
        for (int k = 0; k < ANTS; k++) {
            for (int i = 0; i < NL; i++) {
                double pOn = tau[i][1] * eta[i];
                double pOff = tau[i][0];
                sel[k][i] = rnd() < pOn / (pOn + pOff) ? 1 : 0;
            }
            f[k] = fitness(sel[k]);
            if (f[k] > bestF) { bestF = f[k]; for (int i = 0; i < NL; i++) best[i] = sel[k][i]; }
        }
        for (int i = 0; i < NL; i++) { tau[i][0] *= (1 - RHO); tau[i][1] *= (1 - RHO); }
        for (int k = 0; k < ANTS; k++) {
            double dep = f[k] > 0 ? f[k] / 100 : 0;
            for (int i = 0; i < NL; i++) tau[i][sel[k][i]] += dep;
        }
        if (it % 10 == 0) cout << "Iteration " << it << " : best fitness = " << bestF << "\n";
    }

    double cost = 0;
    cout << "\nSelected Tower Locations :\n";
    for (int i = 0; i < NL; i++)
        if (best[i]) {
            cout << "  L" << i + 1 << " at (" << tx[i] << ", " << ty[i] << "), radius " << radius[i] << ", cost " << instCost[i] << "\n";
            cost += instCost[i];
        }
    cout << "Coverage : " << coverage(best) << "%\n";
    cout << "Total Installation Cost : " << cost << " lakh\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Ten possible tower locations are nodes; each has a position, a coverage
// radius and an installation cost. The city is a 20 x 20 grid of points. For
// every location, pheromone is kept for two decisions: tau[i][1] (build) and
// tau[i][0] (do not build). The heuristic eta = covered area / cost makes
// cost-effective towers attractive. Each ant goes through all locations and
// builds tower i with probability tau1 x eta / (tau1 x eta + tau0), giving a
// candidate set of towers. Fitness = coverage % - 0.8 x total cost, rewarding
// coverage and penalising cost. Pheromone evaporates and each ant reinforces
// its decisions in proportion to its fitness. The best set of towers, its
// coverage and total cost are displayed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How are tower locations represented?
//     As nodes, each with position, radius and installation cost.
// Q2. What decision does an ant make for each location?
//     Whether to build a tower there (1) or not (0).
// Q3. Why are there two pheromone values per location?
//     One for "build" and one for "skip", so both decisions can be learned.
// Q4. What is the heuristic information?
//     Coverage area divided by installation cost (cost-effectiveness).
// Q5. What is the fitness function?
//     Coverage percentage - 0.8 x total installation cost.
// Q6. How is coverage computed?
//     Count grid points within the radius of at least one selected tower.
// Q7. How is pheromone updated based on quality?
//     Each ant adds fitness/100 to the pheromone of its decisions.
// Q8. Why are negative fitness ants ignored for deposit?
//     Poor solutions should not reinforce their choices.
// Q9. What is the trade-off in this problem?
//     More towers increase coverage but also cost.
// Q10. Which classic problem is this similar to?
//     Maximum Coverage / Set Cover problem (NP-hard).
// Q11. How would you guarantee at least 90% coverage?
//     Add a large penalty when coverage is below 90%.
// Q12. What is evaporation rate rho here?
//     0.2.
// Q13. How does the weight 0.8 affect the result?
//     Higher weight selects fewer, cheaper towers; lower weight selects more towers.
// Q14. What other algorithms could solve it?
//     Greedy set cover, GA, PSO, integer programming.
// Q15. What is the output of the program?
//     Selected tower positions, coverage percentage and total installation cost.
// Q16. How would you handle interference between towers?
//     Penalise heavy overlap in the fitness function.
