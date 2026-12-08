#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NP = 6, NM = 3, P = 50, ITER = 300;
int procTime[NP][NM] = {
    {4, 6, 5},
    {3, 2, 4},
    {6, 5, 3},
    {2, 3, 2},
    {5, 4, 6},
    {3, 4, 2}
};
double costPerHour[NM] = {50, 35, 40};
double capacity[NM] = {10, 9, 8};
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double fitness(double x[], bool show = false) {
    double load[NM] = {0}, cost = 0, penalty = 0, makespan = 0;
    for (int p = 0; p < NP; p++) {
        int m = (int)x[p];
        load[m] += procTime[p][m];
        cost += procTime[p][m] * costPerHour[m];
    }
    for (int m = 0; m < NM; m++) {
        if (load[m] > capacity[m]) penalty += 1000 * (load[m] - capacity[m]);
        if (load[m] > makespan) makespan = load[m];
        if (show) cout << "  M" << m + 1 << " load : " << load[m] << " h / capacity " << capacity[m] << " h\n";
    }
    if (show) cout << "  Production cost = Rs " << cost << ", completion time = " << makespan << " h\n";
    return cost + 20 * makespan + penalty;
}

int main() {
    srand(time(0));
    double x[P][NP], v[P][NP], pbest[P][NP], pbestF[P], gbest[NP], gbestF = 1e18;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < NP; d++) {
            x[i][d] = rnd() * NM * 0.999;
            v[i][d] = (rnd() - 0.5);
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = fitness(x[i]);
        if (pbestF[i] < gbestF) { gbestF = pbestF[i]; for (int d = 0; d < NP; d++) gbest[d] = x[i][d]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < NP; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > NM - 0.001) x[i][d] = NM - 0.001;
            }
            double f = fitness(x[i]);
            if (f < pbestF[i]) { pbestF[i] = f; for (int d = 0; d < NP; d++) pbest[i][d] = x[i][d]; }
            if (f < gbestF) { gbestF = f; for (int d = 0; d < NP; d++) gbest[d] = x[i][d]; }
        }
        if (t % 40 == 0) cout << "Iteration " << t << " : fitness = " << gbestF << "\n";
    }

    cout << "\nOptimised Production Plan :\n";
    for (int p = 0; p < NP; p++)
        cout << "  Product " << p + 1 << " -> Machine M" << (int)gbest[p] + 1
             << " (" << procTime[p][(int)gbest[p]] << " h)\n";
    fitness(gbest, true);
    return 0;
}

// ============================ EXPLANATION ============================
// Six products must be made on three machines. procTime[p][m] is the time
// product p needs on machine m, every machine has an hourly cost and a limited
// capacity (hours available). A particle is a production allocation: 6
// dimensions with values in [0, 3); the integer part tells which machine makes
// each product. fitness() computes total production cost (hours x cost per
// hour), completion time (the most loaded machine) and a penalty for any
// machine used beyond its capacity, and returns cost + 20 x completion time +
// penalty (minimise). Standard PSO velocity/position updates are applied with
// clamping, and pBest/gBest are maintained. The best allocation is printed with
// the machine loads, total cost and completion time.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is a production allocation here?
//     The machine chosen for each product.
// Q2. How is a particle decoded?
//     Integer part of each dimension gives the machine index.
// Q3. What are the two objectives?
//     Minimise production cost and completion time (makespan).
// Q4. How are they combined?
//     Weighted sum: cost + 20 x completion time.
// Q5. How is machine capacity enforced?
//     A penalty of 1000 per hour over capacity.
// Q6. What is completion time here?
//     The load of the busiest machine (machines run in parallel).
// Q7. Why might the cheapest machine not get every product?
//     Its capacity and the completion-time term limit how much it can take.
// Q8. Explain inertia weight.
//     Fraction of old velocity kept; higher means more exploration.
// Q9. What happens if positions go outside [0, 3)?
//     They are clamped back to the valid range.
// Q10. What is the size of the search space?
//     3^6 = 729 allocations.
// Q11. What is a weighted-sum multi-objective method?
//     Combining objectives with weights into a single function.
// Q12. How would you get different trade-offs?
//     Change the weight on completion time and rerun.
// Q13. What is the role of pBest?
//     Remembers each particle's best allocation found so far.
// Q14. Is PSO guaranteed to find the optimum?
//     No, it is a stochastic heuristic.
// Q15. What other algorithm could solve this exactly?
//     Integer linear programming or exhaustive search for small sizes.
// Q16. What does the final output show?
//     Machine per product, loads vs capacity, total cost and completion time.
