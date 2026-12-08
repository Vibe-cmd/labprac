#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int D = 5, P = 30, ITER = 200;
double demand[D] = {40, 25, 35, 30, 20};
double capA[D] = {30, 25, 20, 30, 15};
double capB[D] = {25, 20, 30, 15, 20};
double lossA[D] = {0.8, 1.2, 1.0, 0.6, 1.5};
double lossB[D] = {1.1, 0.7, 0.9, 1.4, 0.8};
double kA = 0.010, kB = 0.015;
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double energy(double fA[]) {
    double totalA = 0, totalB = 0, e = 0, penalty = 0;
    for (int i = 0; i < D; i++) {
        double fB = demand[i] - fA[i];
        totalA += fA[i];
        totalB += fB;
        e += lossA[i] * fA[i] + lossB[i] * fB;
        if (fA[i] > capA[i]) penalty += 100 * (fA[i] - capA[i]);
        if (fB > capB[i]) penalty += 100 * (fB - capB[i]);
    }
    return e + kA * totalA * totalA + kB * totalB * totalB + penalty;
}

int main() {
    srand(time(0));
    double x[P][D], v[P][D], pbest[P][D], pbestF[P], gbest[D], gbestF = 1e18;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < D; d++) {
            x[i][d] = rnd() * demand[d];
            v[i][d] = 0;
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = energy(x[i]);
        if (pbestF[i] < gbestF) { gbestF = pbestF[i]; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < D; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > demand[d]) x[i][d] = demand[d];
            }
            double f = energy(x[i]);
            if (f < pbestF[i]) { pbestF[i] = f; for (int d = 0; d < D; d++) pbest[i][d] = x[i][d]; }
            if (f < gbestF) { gbestF = f; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
        }
        if (t % 40 == 0) cout << "Iteration " << t << " : pumping energy = " << gbestF << " kWh\n";
    }

    cout << "\nOptimised Water Distribution (litres/s) :\n";
    cout << "Area\tDemand\tFrom Pump A\tFrom Pump B\n";
    for (int d = 0; d < D; d++)
        cout << "A" << d + 1 << "\t" << demand[d] << "\t" << gbest[d] << "\t\t" << demand[d] - gbest[d] << "\n";
    cout << "Minimum Pumping Energy : " << gbestF << " kWh\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Two pumping stations (A and B) supply five residential areas. Area i needs
// demand[i] units of water. A particle has 5 dimensions: fA[i], the flow sent
// from pump A to area i; the rest (demand - fA) comes from pump B, so every
// area's minimum demand is always met exactly. Each pipeline has a capacity
// (capA, capB) and an energy cost per unit (lossA, lossB). Pump energy also
// grows with the square of its total flow (kA, kB), so it is better to share
// load. Fitness = pipeline energy + pump energy + penalty for exceeding any
// pipeline capacity (minimise). Positions are clamped to [0, demand]. Standard
// PSO updates are applied and the optimised distribution from each pump with
// the minimum energy is printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What does a particle represent?
//     Flow from pump A to each of the 5 areas (the rest comes from pump B).
// Q2. How is the minimum demand guaranteed?
//     Pump B supplies demand - fA, so total supply always equals demand.
// Q3. How are pipeline capacities handled?
//     A penalty is added if flow in a pipe exceeds its capacity.
// Q4. What is the fitness function?
//     Pipeline energy + quadratic pumping energy + capacity penalty.
// Q5. Why is pumping energy quadratic?
//     Friction losses grow faster than flow; doubling flow more than doubles energy.
// Q6. Why are positions clamped to [0, demand]?
//     Negative flows or supplying more than demand from one pump are invalid.
// Q7. What is the effect of the quadratic term?
//     It encourages balancing the load between pumps.
// Q8. Explain the PSO update equations.
//     v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x); x = x + v.
// Q9. Why initial velocity 0?
//     Particles start stationary and are pulled by pBest/gBest.
// Q10. What real factors are ignored?
//     Pressure heads, elevation, time-varying demand and tank storage.
// Q11. How could you handle time-varying demand?
//     Optimise separately for each hour or add time as a dimension.
// Q12. Why is PSO suitable here?
//     Continuous decision variables and a smooth non-linear objective.
// Q13. What is a penalty function?
//     An extra cost added for constraint violation.
// Q14. How would you add a third pump?
//     Use two variables per area (flows from A and B), the third pump supplying the rest.
// Q15. What is convergence in PSO?
//     When gBest stops improving and particles cluster near it.
// Q16. Give the output of this program.
//     Flow from each pump to each area and the minimum pumping energy.
