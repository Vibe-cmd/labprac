#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NV = 10, NC = 30, P = 40, ITER = 300;
double cx[NC], cy[NC], need[NC], battery[NV], rate[NV];
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double vehicleEnergy(double pos[], int v) {
    double e = 0, x = 50, y = 50;
    for (int i = 0; i < NC; i++)
        if ((int)pos[i] == v) {
            e += rate[v] * hypot(cx[i] - x, cy[i] - y) + need[i];
            x = cx[i]; y = cy[i];
        }
    return e + rate[v] * hypot(x - 50, y - 50);
}

double fitness(double pos[]) {
    double total = 0;
    for (int v = 0; v < NV; v++) {
        double e = vehicleEnergy(pos, v);
        total += e;
        if (e > battery[v]) total += 1000 + 10 * (e - battery[v]);
    }
    return total;
}

int main() {
    srand(7);
    for (int i = 0; i < NC; i++) { cx[i] = rand() % 101; cy[i] = rand() % 101; need[i] = 2 + rand() % 5; }
    for (int v = 0; v < NV; v++) { battery[v] = 120 + rand() % 60; rate[v] = 0.3 + (rand() % 30) / 100.0; }
    srand(time(0));

    double x[P][NC], vel[P][NC], pbest[P][NC], pbestF[P], gbest[NC], gbestF = 1e18;
    for (int i = 0; i < P; i++) {
        for (int d = 0; d < NC; d++) {
            x[i][d] = rnd() * NV * 0.999;
            vel[i][d] = (rnd() - 0.5) * 2;
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = fitness(x[i]);
        if (pbestF[i] < gbestF) { gbestF = pbestF[i]; for (int d = 0; d < NC; d++) gbest[d] = x[i][d]; }
    }
    double initialF = gbestF;

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < NC; d++) {
                vel[i][d] = w * vel[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += vel[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > NV - 0.001) x[i][d] = NV - 0.001;
            }
            double f = fitness(x[i]);
            if (f < pbestF[i]) { pbestF[i] = f; for (int d = 0; d < NC; d++) pbest[i][d] = x[i][d]; }
            if (f < gbestF) { gbestF = f; for (int d = 0; d < NC; d++) gbest[d] = x[i][d]; }
        }
        if (t % 50 == 0) cout << "Iteration " << t << " : total energy = " << gbestF << "\n";
    }

    cout << "\nOptimised Delivery Solution :\n";
    for (int v = 0; v < NV; v++) {
        cout << "  EV" << v + 1 << " : ";
        for (int i = 0; i < NC; i++)
            if ((int)gbest[i] == v) cout << "C" << i + 1 << " ";
        cout << "| energy " << (int)vehicleEnergy(gbest, v) << " / " << (int)battery[v] << "\n";
    }
    cout << "\nEnergy before optimisation (best random solution) : " << initialF << "\n";
    cout << "Energy after optimisation : " << gbestF << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Same fleet data as the GA version: 30 customers (location, delivery energy)
// and 10 EVs (battery capacity, energy per km), generated with a fixed seed.
// A particle has 30 real numbers in [0, 10); the integer part of dimension i is
// the EV that serves customer i, so each particle is a complete delivery
// solution where every customer is served. Each EV starts at the depot (50, 50),
// visits its customers and returns; energy = rate x distance + delivery needs.
// Fitness = total energy + penalty when a vehicle exceeds its battery. Standard
// PSO updates velocity with inertia, cognitive (pBest) and social (gBest)
// terms; positions are clamped to the valid range. Energy of the best initial
// (random) solution is compared with the final gBest.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is a discrete assignment represented in PSO?
//     Continuous positions in [0, 10); the integer part gives the vehicle index.
// Q2. What is this decoding called?
//     Random-key / floor-based encoding of a continuous position into a discrete solution.
// Q3. What does a particle represent?
//     A full delivery plan: vehicle for each of the 30 customers.
// Q4. What is the fitness function?
//     Total energy consumption + battery-violation penalty.
// Q5. How is the battery constraint handled?
//     Penalty of 1000 + 10 x excess energy for each overloaded vehicle.
// Q6. Why clamp positions to [0, NV)?
//     So the decoded vehicle index is always valid.
// Q7. What is pBest and gBest?
//     Best solution found by one particle and by the whole swarm.
// Q8. What is the cognitive component?
//     c1*r1*(pBest - x): pulls the particle toward its own best.
// Q9. What is the social component?
//     c2*r2*(gBest - x): pulls the particle toward the swarm's best.
// Q10. How is before/after compared?
//     Energy of the best initial random solution vs final gBest.
// Q11. Why might some EVs be unused?
//     Using fewer efficient vehicles can reduce total energy.
// Q12. Is PSO naturally suited for discrete problems?
//     No, it was designed for continuous spaces; encoding tricks or binary PSO are needed.
// Q13. What is velocity clamping?
//     Limiting velocity to a maximum to avoid explosion.
// Q14. What are the stopping criteria?
//     Fixed number of iterations (300 here) or no improvement.
// Q15. How would you add time windows?
//     Add a penalty for late arrival at each customer.
// Q16. Why is a fixed seed used for data?
//     To get the same problem instance on every run.
