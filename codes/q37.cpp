#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NVM = 10, NT = 20, P = 40, ITER = 300;
int cpuNeed[NT], memNeed[NT], cpuCap[NVM], memCap[NVM];
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double fitness(double pos[], bool show = false) {
    double cpuU[NVM] = {0}, memU[NVM] = {0};
    for (int t = 0; t < NT; t++) {
        cpuU[(int)pos[t]] += cpuNeed[t];
        memU[(int)pos[t]] += memNeed[t];
    }
    double penalty = 0, mean = 0, var = 0, waste = 0;
    for (int v = 0; v < NVM; v++) {
        if (cpuU[v] > cpuCap[v]) penalty += 100 * (cpuU[v] - cpuCap[v]);
        if (memU[v] > memCap[v]) penalty += 100 * (memU[v] - memCap[v]);
        cpuU[v] /= cpuCap[v];
        memU[v] /= memCap[v];
        waste += fabs(cpuU[v] - memU[v]);
        mean += cpuU[v] / NVM;
    }
    for (int v = 0; v < NVM; v++) var += (cpuU[v] - mean) * (cpuU[v] - mean) / NVM;
    if (show)
        for (int v = 0; v < NVM; v++)
            cout << "  VM" << v + 1 << " : CPU " << (int)(cpuU[v] * 100) << "%  MEM " << (int)(memU[v] * 100) << "%\n";
    return penalty + 10 * sqrt(var) + waste;
}

int main() {
    srand(3);
    for (int t = 0; t < NT; t++) { cpuNeed[t] = 1 + rand() % 4; memNeed[t] = 2 + rand() % 6; }
    for (int v = 0; v < NVM; v++) { cpuCap[v] = 6 + rand() % 4; memCap[v] = 12 + rand() % 8; }
    srand(time(0));

    double x[P][NT], vel[P][NT], pbest[P][NT], pbestF[P], gbest[NT], gbestF = 1e18;
    for (int i = 0; i < P; i++) {
        for (int d = 0; d < NT; d++) {
            x[i][d] = rnd() * NVM * 0.999;
            vel[i][d] = (rnd() - 0.5) * 2;
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = fitness(x[i]);
        if (pbestF[i] < gbestF) { gbestF = pbestF[i]; for (int d = 0; d < NT; d++) gbest[d] = x[i][d]; }
    }

    cout << "BEFORE optimisation : fitness = " << fitness(x[0]) << "\n";
    fitness(x[0], true);

    for (int t = 1; t <= ITER; t++)
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < NT; d++) {
                vel[i][d] = w * vel[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += vel[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > NVM - 0.001) x[i][d] = NVM - 0.001;
            }
            double f = fitness(x[i]);
            if (f < pbestF[i]) { pbestF[i] = f; for (int d = 0; d < NT; d++) pbest[i][d] = x[i][d]; }
            if (f < gbestF) { gbestF = f; for (int d = 0; d < NT; d++) gbest[d] = x[i][d]; }
        }

    cout << "\nAFTER optimisation : fitness = " << gbestF << "\n";
    fitness(gbest, true);
    cout << "\nBest allocation : ";
    for (int t = 0; t < NT; t++) cout << "T" << t + 1 << "->VM" << (int)gbest[t] + 1 << " ";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// 20 tasks (CPU, memory demand) are allocated to 10 VMs (CPU, memory capacity).
// A particle has 20 dimensions with values in [0, 10); floor(value) is the VM
// that runs that task. fitness() computes each VM's CPU and memory utilisation
// and returns: penalty for exceeding capacity + 10 x standard deviation of CPU
// utilisation (load imbalance) + sum of |CPU% - MEM%| (resource wastage).
// The swarm is initialised randomly; each iteration updates velocity with the
// PSO equation, moves the particle, clamps it to the valid range and updates
// pBest and gBest. The utilisation of every VM is printed for a random
// allocation (before) and for gBest (after) to compare resource utilisation.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What does a particle represent?
//     A task-to-VM allocation for all 20 tasks.
// Q2. How is a continuous position converted to a VM?
//     By taking the integer part (floor) of each dimension.
// Q3. What three terms make up the fitness?
//     Overload penalty, load imbalance and resource wastage.
// Q4. How is the VM capacity constraint considered?
//     A large penalty is added for any CPU or memory overload.
// Q5. How is load imbalance measured?
//     Standard deviation of CPU utilisation across VMs.
// Q6. What is resource wastage?
//     Imbalance between CPU and memory use on the same VM.
// Q7. Explain the velocity update.
//     v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x).
// Q8. What is the position update?
//     x = x + v, followed by clamping to [0, NVM).
// Q9. What is the swarm size and number of iterations?
//     40 particles and 300 iterations.
// Q10. How is improvement shown?
//     VM utilisation and fitness before and after optimisation.
// Q11. What is the difference between global-best and local-best PSO?
//     gBest uses the whole swarm's best; lBest uses only neighbours' best.
// Q12. Why is PSO popular for cloud scheduling?
//     Few parameters, easy to implement and fast convergence.
// Q13. What does inertia weight balance?
//     Exploration (high w) versus exploitation (low w).
// Q14. Why does the same seed for data matter?
//     Before/after values are comparable on the same instance.
// Q15. What is a limitation of this encoding?
//     Small position changes may not change the VM, causing flat regions.
// Q16. How would you include task priority?
//     Add a weighted term so high-priority tasks go to less loaded VMs.
