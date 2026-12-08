#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int P = 30, D = 4, ITER = 100;
const double GMIN = 10, GMAX = 60, LOST = 4, SAT = 0.5;
double arrival[D] = {0.10, 0.06, 0.15, 0.05};
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double avgWait(double g[]) {
    double C = D * LOST;
    for (int i = 0; i < D; i++) C += g[i];
    double wait = 0, total = 0, penalty = 0;
    for (int i = 0; i < D; i++) {
        double red = C - g[i];
        wait += arrival[i] * red * red / (2 * C);
        total += arrival[i];
        double extra = arrival[i] * C - SAT * g[i];
        if (extra > 0) penalty += 50 * extra;
    }
    return wait / total + penalty;
}

int main() {
    srand(time(0));
    double x[P][D], v[P][D], pbest[P][D], pbestF[P], gbest[D], gbestF = 1e18;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < D; d++) {
            x[i][d] = GMIN + rnd() * (GMAX - GMIN);
            v[i][d] = (rnd() - 0.5) * 10;
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = avgWait(x[i]);
        if (pbestF[i] < gbestF) {
            gbestF = pbestF[i];
            for (int d = 0; d < D; d++) gbest[d] = x[i][d];
        }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < D; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < GMIN) x[i][d] = GMIN;
                if (x[i][d] > GMAX) x[i][d] = GMAX;
            }
            double f = avgWait(x[i]);
            if (f < pbestF[i]) {
                pbestF[i] = f;
                for (int d = 0; d < D; d++) pbest[i][d] = x[i][d];
            }
            if (f < gbestF) {
                gbestF = f;
                for (int d = 0; d < D; d++) gbest[d] = x[i][d];
            }
        }
        if (t % 10 == 0)
            cout << "Iter " << t << "\t" << gbestF << "\t" << string((int)gbestF, '#') << "\n";
    }

    double initial[D] = {30, 30, 30, 30};
    cout << "\nSignal\tInitial\tOptimised green\n";
    for (int d = 0; d < D; d++) cout << "S" << d + 1 << "\t" << initial[d] << " s\t" << gbest[d] << " s\n";
    cout << "\nAverage waiting time (incl. queue penalty) : initial = " << avgWait(initial)
         << " s, optimised = " << gbestF << " s\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Each particle is a set of 4 green durations (one per signal), kept within
// [10, 60] s. The cycle length C = sum of greens + 4 s lost time per phase.
// Average waiting time uses red^2 / (2C) per direction weighted by arrival
// rates, plus a penalty if the green is too short to clear the vehicles that
// arrive in one cycle. Positions and velocities are initialised randomly. In
// every iteration each particle updates its velocity using
//   v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x)
// then moves x = x + v and is clamped to the min/max green limits. If the new
// position is better, the particle's pBest (and possibly the swarm's gBest) is
// updated. Every 10 iterations gBest fitness is printed with a '#' bar as a text
// plot. Finally the optimised timings are compared with an equal 30 s plan.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Particle Swarm Optimisation?
//     A population-based optimiser inspired by bird flocking / fish schooling.
// Q2. What does each particle represent here?
//     A set of 4 green signal durations.
// Q3. What is pBest?
//     The best position a particle has found so far.
// Q4. What is gBest?
//     The best position found by the whole swarm.
// Q5. Write the velocity update equation.
//     v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x).
// Q6. What is the role of inertia weight w?
//     Controls how much previous velocity is kept (exploration vs exploitation).
// Q7. What are c1 and c2?
//     Cognitive (self) and social acceleration coefficients.
// Q8. Why are r1 and r2 random?
//     They add stochastic behaviour so particles explore differently.
// Q9. How are min/max green constraints applied?
//     Positions are clamped to [GMIN, GMAX] after each update.
// Q10. What is the fitness function?
//     Average vehicle waiting time plus a queue overflow penalty.
// Q11. How is PSO different from GA?
//     PSO has no crossover/mutation; particles move using velocity and memory.
// Q12. What happens if w is very large?
//     Particles fly too fast and may not converge.
// Q13. What is premature convergence in PSO?
//     All particles collapse to a local optimum early.
// Q14. How is fitness improvement plotted?
//     gBest value printed every 10 iterations with a bar of '#'.
// Q15. Why does a busier direction get more green?
//     Its queue would overflow otherwise, causing longer waits.
// Q16. What are typical parameter values?
//     w = 0.4-0.9, c1 = c2 = about 1.5-2.0.
