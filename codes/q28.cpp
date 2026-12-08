#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NVM = 10, NT = 20, POP = 60, GEN = 300;
int cpuNeed[NT], memNeed[NT];
int cpuCap[NVM], memCap[NVM];
int pop[POP][NT], newPop[POP][NT], best[NT], initial[NT];

double fitness(int c[], bool show) {
    double cpuU[NVM], memU[NVM];
    for (int v = 0; v < NVM; v++) { cpuU[v] = 0; memU[v] = 0; }
    for (int t = 0; t < NT; t++) {
        cpuU[c[t]] += cpuNeed[t];
        memU[c[t]] += memNeed[t];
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

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (fitness(pop[a], false) < fitness(pop[b], false)) return a;
    return b;
}

int main() {
    srand(3);
    for (int t = 0; t < NT; t++) { cpuNeed[t] = 1 + rand() % 4; memNeed[t] = 2 + rand() % 6; }
    for (int v = 0; v < NVM; v++) { cpuCap[v] = 6 + rand() % 4; memCap[v] = 12 + rand() % 8; }
    srand(time(0));

    for (int i = 0; i < POP; i++)
        for (int t = 0; t < NT; t++) pop[i][t] = rand() % NVM;

    for (int t = 0; t < NT; t++) { initial[t] = pop[0][t]; best[t] = pop[0][t]; }
    cout << "BEFORE optimisation (random allocation), fitness = " << fitness(initial, false) << "\n";
    fitness(initial, true);

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++)
            if (fitness(pop[i], false) < fitness(best, false))
                for (int t = 0; t < NT; t++) best[t] = pop[i][t];

        for (int t = 0; t < NT; t++) newPop[0][t] = best[t];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            int cut = rand() % NT;
            for (int t = 0; t < NT; t++) {
                if (t < cut) newPop[i][t] = pop[p1][t];
                else newPop[i][t] = pop[p2][t];
                if (rand() % 100 < 5) newPop[i][t] = rand() % NVM;
            }
        }
        for (int i = 0; i < POP; i++)
            for (int t = 0; t < NT; t++) pop[i][t] = newPop[i][t];
    }

    cout << "\nAFTER optimisation, fitness = " << fitness(best, false) << "\n";
    fitness(best, true);
    cout << "\nTask allocation : ";
    for (int t = 0; t < NT; t++) cout << "T" << t + 1 << "->VM" << best[t] + 1 << " ";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// 20 tasks with CPU and memory demands must be placed on 10 VMs with CPU and
// memory capacities (generated with a fixed seed). A chromosome has 20 genes:
// gene t = VM that runs task t. fitness() adds up the load on every VM and
// computes: (1) a heavy penalty for any overloaded VM, (2) load imbalance as
// the standard deviation of CPU utilisation across VMs, and (3) resource
// wastage as |CPU% - MEM%| on each VM (unbalanced use of resources leaves one
// of them idle). The total is minimised. The GA uses elitism, tournament
// selection, single-point crossover and random-reset mutation. Utilisation of
// every VM is printed before (a random allocation) and after optimisation so
// the improvement can be compared.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is task-to-VM allocation encoded?
//     Gene t holds the VM index assigned to task t.
// Q2. What does the fitness function measure?
//     Overload penalty + load imbalance (std dev) + resource wastage.
// Q3. How are overloaded VMs penalised?
//     100 x the amount by which CPU or memory exceeds capacity.
// Q4. What is load imbalance?
//     The spread of utilisation across VMs; measured by standard deviation.
// Q5. What is resource wastage?
//     Capacity left unusable because one resource is full while the other is idle.
// Q6. Why compare before and after?
//     To show the improvement achieved by the GA.
// Q7. Which crossover is used?
//     Single-point crossover.
// Q8. Which mutation is used?
//     Random reset: a task moves to a random VM with 5% probability.
// Q9. Why fixed seed srand(3) for data?
//     So the problem data stays the same every run.
// Q10. What is this problem known as?
//     Multi-dimensional bin packing / VM placement problem.
// Q11. Is this single or multi-objective?
//     Multi-objective, combined into one weighted sum.
// Q12. What is the weighted sum approach?
//     Combining several objectives using weights into one fitness value.
// Q13. What would Pareto optimisation do?
//     Keep a set of non-dominated solutions instead of one weighted best (e.g. NSGA-II).
// Q14. How can GA handle VM migration costs?
//     Add a cost for moving tasks from their current VM.
// Q15. Why is GA suitable for cloud scheduling?
//     Large combinatorial search space with complex objectives.
// Q16. What does elitism guarantee?
//     Best fitness never gets worse from one generation to the next.
