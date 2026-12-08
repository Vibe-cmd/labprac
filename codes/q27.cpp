#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

const int NP = 5, NM = 3, POP = 30, GEN = 100;
int procTime[NP][NM] = {
    {4, 3, 2},
    {2, 5, 3},
    {3, 2, 4},
    {5, 4, 1},
    {1, 3, 5}
};
int machineReady[NM] = {0, 2, 1};

int makespan(vector<int> &seq, int start[NP][NM]) {
    int freeAt[NM];
    for (int m = 0; m < NM; m++) freeAt[m] = machineReady[m];
    for (int p : seq) {
        int prevEnd = 0;
        for (int m = 0; m < NM; m++) {
            int s = max(prevEnd, freeAt[m]);
            start[p][m] = s;
            prevEnd = s + procTime[p][m];
            freeAt[m] = prevEnd;
        }
    }
    return freeAt[NM - 1];
}

int fitness(vector<int> &seq) {
    int st[NP][NM];
    return makespan(seq, st);
}

vector<int> tournament(vector<vector<int>> &pop) {
    vector<int> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return fitness(a) < fitness(b) ? a : b;
}

vector<int> orderCrossover(vector<int> &p1, vector<int> &p2) {
    int l = rand() % NP, r = rand() % NP;
    if (l > r) swap(l, r);
    vector<int> child(NP, -1);
    for (int i = l; i <= r; i++) child[i] = p1[i];
    int pos = (r + 1) % NP;
    for (int k = 0; k < NP; k++) {
        int gene = p2[(r + 1 + k) % NP];
        if (find(child.begin(), child.end(), gene) == child.end()) {
            child[pos] = gene;
            pos = (pos + 1) % NP;
        }
    }
    return child;
}

int main() {
    srand(time(0));
    vector<vector<int>> pop(POP, vector<int>(NP));
    for (auto &c : pop) {
        for (int i = 0; i < NP; i++) c[i] = i;
        for (int k = NP - 1; k > 0; k--) swap(c[k], c[rand() % (k + 1)]);
    }

    vector<int> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &c : pop)
            if (fitness(c) < fitness(best)) best = c;
        vector<vector<int>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<int> p1 = tournament(pop), p2 = tournament(pop);
            vector<int> child = orderCrossover(p1, p2);
            if (rand() % 100 < 20) swap(child[rand() % NP], child[rand() % NP]);
            next.push_back(child);
        }
        pop = next;
        if (g % 20 == 0) cout << "Generation " << g << " : makespan = " << fitness(best) << "\n";
    }

    int st[NP][NM];
    int ms = makespan(best, st);
    cout << "\nBest product sequence : ";
    for (int p : best) cout << "P" << p + 1 << " ";
    cout << "\n\nProduction Schedule :\n";
    for (int p : best) {
        cout << "  P" << p + 1 << " : ";
        for (int m = 0; m < NM; m++)
            cout << "M" << m + 1 << "[" << st[p][m] << "-" << st[p][m] + procTime[p][m] << "] ";
        cout << "\n";
    }
    cout << "Minimum Makespan : " << ms << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Every product must go through machines M1 -> M2 -> M3 in that order (flow
// shop) with given processing times. Machines become available at different
// times (machineReady). A chromosome is a permutation of the 5 products, i.e.
// the order in which products enter production. makespan() simulates the
// schedule: each operation starts at max(end of the product's previous
// operation, time the machine becomes free), which respects both operation
// dependencies and machine availability. The completion time of the last
// operation is the makespan (fitness, minimise). The GA uses elitism,
// tournament selection, Order Crossover and swap mutation, then prints the best
// sequence with start-end times on every machine.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is makespan?
//     Total time from start until the last product finishes.
// Q2. How is a schedule encoded?
//     As a permutation of products (processing sequence).
// Q3. How are operation dependencies handled?
//     A product's operation on M(k+1) starts only after its M(k) operation ends.
// Q4. How is machine availability handled?
//     freeAt[m] starts at machineReady[m] and is updated after each operation.
// Q5. Why is a permutation chromosome suitable?
//     Each product must appear exactly once in the sequence.
// Q6. Which crossover keeps a valid permutation?
//     Order Crossover (OX).
// Q7. What is this problem called?
//     Permutation Flow Shop Scheduling Problem.
// Q8. Is it NP-hard?
//     Yes, for 3 or more machines.
// Q9. What is Johnson's rule?
//     An exact method for the 2-machine flow shop.
// Q10. What is the decoding step in GA?
//     Converting the chromosome (sequence) into an actual timed schedule.
// Q11. What mutation is used?
//     Swap mutation with 20% probability.
// Q12. How big is the search space?
//     5! = 120 sequences.
// Q13. Why is GA useful if the space is small here?
//     The same method scales to many products where enumeration is impossible.
// Q14. What does fitness() return?
//     The makespan of the decoded schedule.
// Q15. What is idle time?
//     Time a machine waits because the product is not ready yet.
// Q16. How would you minimise total completion time instead?
//     Sum the finish times of all products as the fitness.
