#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int D = 5, P = 30, ITER = 200;
const double DEMAND = 500;
double pmin[D] = {50, 40, 30, 60, 20};
double pmax[D] = {150, 120, 100, 180, 90};
double a[D] = {100, 120, 80, 150, 60};
double b[D] = {2.0, 1.8, 2.2, 1.6, 2.4};
double c[D] = {0.010, 0.012, 0.008, 0.015, 0.009};
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

void repair(double p[]) {
    for (int it = 0; it < 20; it++) {
        double sum = 0;
        for (int i = 0; i < D; i++) {
            if (p[i] < pmin[i]) p[i] = pmin[i];
            if (p[i] > pmax[i]) p[i] = pmax[i];
            sum += p[i];
        }
        double diff = DEMAND - sum;
        if (diff > -0.01 && diff < 0.01) return;
        for (int i = 0; i < D; i++) p[i] += diff / D;
    }
}

double cost(double p[]) {
    double total = 0, sum = 0;
    for (int i = 0; i < D; i++) {
        total += a[i] + b[i] * p[i] + c[i] * p[i] * p[i];
        sum += p[i];
    }
    double gap = sum - DEMAND;
    return total + 1000 * (gap > 0 ? gap : -gap);
}

int main() {
    srand(time(0));
    double x[P][D], v[P][D], pbest[P][D], pbestF[P], gbest[D], gbestF = 1e18;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < D; d++) {
            x[i][d] = pmin[d] + rnd() * (pmax[d] - pmin[d]);
            v[i][d] = 0;
        }
        repair(x[i]);
        for (int d = 0; d < D; d++) pbest[i][d] = x[i][d];
        pbestF[i] = cost(x[i]);
        if (pbestF[i] < gbestF) { gbestF = pbestF[i]; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < D; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
            }
            repair(x[i]);
            double f = cost(x[i]);
            if (f < pbestF[i]) { pbestF[i] = f; for (int d = 0; d < D; d++) pbest[i][d] = x[i][d]; }
            if (f < gbestF) { gbestF = f; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
        }
        if (t % 40 == 0) cout << "Iteration " << t << " : cost = " << gbestF << "\n";
    }

    cout << "\nOptimal Power Distribution (Demand = " << DEMAND << " MW)\n";
    double total = 0;
    for (int d = 0; d < D; d++) {
        cout << "  G" << d + 1 << " : " << gbest[d] << " MW  (" << pmin[d] << "-" << pmax[d] << ")\n";
        total += gbest[d];
    }
    cout << "Total Generation : " << total << " MW\n";
    cout << "Minimum Generation Cost : Rs " << gbestF << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Each particle is a 5-dimensional vector of generator outputs (MW). The cost
// of generator i is a + b*P + c*P^2 and the total cost is the fitness to be
// minimised. Constraints: every output must lie in [Pmin, Pmax] and the sum
// must equal the demand of 500 MW. After every PSO position update the
// repair() function clamps each output to its limits and spreads the remaining
// mismatch equally over all generators (repeating until the total matches the
// demand); a penalty covers any tiny leftover gap. Velocity and position are
// updated with the standard PSO equations and pBest / gBest are tracked. The
// optimal power distribution, total generation and minimum cost are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What does each particle represent?
//     The power output of each of the 5 generators.
// Q2. What is the objective?
//     Minimise total generation cost while meeting demand.
// Q3. What is the cost function?
//     Sum of a + b*P + c*P^2 over all generators.
// Q4. How are generator capacity limits handled?
//     Clamping each output to [Pmin, Pmax].
// Q5. How is the demand constraint ensured?
//     The repair function adjusts outputs so the total equals demand.
// Q6. Why is a penalty also included?
//     To discourage any small remaining mismatch after repair.
// Q7. Explain the PSO velocity update.
//     v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x).
// Q8. What is the equal incremental cost criterion?
//     At the optimum (without limits) b_i + 2*c_i*P_i is equal for all generators.
// Q9. Why are cheap generators loaded close to their maximum?
//     Their incremental cost stays lower than others even at high output.
// Q10. Advantage of PSO for ELD?
//     Handles non-smooth costs and constraints without derivatives.
// Q11. What is an equality constraint?
//     A condition that must hold exactly, like sum of outputs = demand.
// Q12. What is an inequality constraint here?
//     Pmin <= P <= Pmax.
// Q13. Why initialise velocity to 0?
//     Particles start at rest; movement is driven by pBest and gBest.
// Q14. How would you include transmission losses?
//     Demand + losses = total generation, with losses from B-coefficients.
// Q15. Compare PSO and GA for this problem.
//     Both work; PSO is usually simpler and converges faster on continuous problems.
// Q16. What output does the program give?
//     MW of each generator, total generation and minimum total cost.
