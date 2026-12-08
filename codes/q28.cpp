#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NVM = 10, NT = 20, POP = 60, GEN = 300;
int cpuNeed[NT], memNeed[NT];
int cpuCap[NVM], memCap[NVM];

double fitness(vector<int> &c, bool show = false) {
    double cpuU[NVM] = {0}, memU[NVM] = {0};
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

vector<int> tournament(vector<vector<int>> &pop) {
    vector<int> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return fitness(a) < fitness(b) ? a : b;
}

int main() {
    srand(3);
    for (int t = 0; t < NT; t++) { cpuNeed[t] = 1 + rand() % 4; memNeed[t] = 2 + rand() % 6; }
    for (int v = 0; v < NVM; v++) { cpuCap[v] = 6 + rand() % 4; memCap[v] = 12 + rand() % 8; }
    srand(time(0));

    vector<vector<int>> pop(POP, vector<int>(NT));
    for (auto &c : pop)
        for (int t = 0; t < NT; t++) c[t] = rand() % NVM;

    vector<int> initial = pop[0];
    cout << "BEFORE optimisation (random allocation), fitness = " << fitness(initial) << "\n";
    fitness(initial, true);

    vector<int> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &c : pop)
            if (fitness(c) < fitness(best)) best = c;
        vector<vector<int>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<int> p1 = tournament(pop), p2 = tournament(pop);
            int cut = rand() % NT;
            vector<int> child = p1;
            for (int t = cut; t < NT; t++) child[t] = p2[t];
            for (int t = 0; t < NT; t++)
                if (rand() % 100 < 5) child[t] = rand() % NVM;
            next.push_back(child);
        }
        pop = next;
    }

    cout << "\nAFTER optimisation, fitness = " << fitness(best) << "\n";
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
