#include <iostream>
#include <cstdlib>
#include <ctime>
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
int pop[POP][NP], newPop[POP][NP], best[NP];
int startAt[NP][NM];

int makespan(int seq[]) {
    int freeAt[NM];
    for (int m = 0; m < NM; m++) freeAt[m] = machineReady[m];
    for (int i = 0; i < NP; i++) {
        int p = seq[i], prevEnd = 0;
        for (int m = 0; m < NM; m++) {
            int s = prevEnd;
            if (freeAt[m] > s) s = freeAt[m];
            startAt[p][m] = s;
            prevEnd = s + procTime[p][m];
            freeAt[m] = prevEnd;
        }
    }
    return freeAt[NM - 1];
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (makespan(pop[a]) < makespan(pop[b])) return a;
    return b;
}

bool contains(int c[], int gene) {
    for (int i = 0; i < NP; i++)
        if (c[i] == gene) return true;
    return false;
}

void orderCrossover(int p1[], int p2[], int child[]) {
    int l = rand() % NP, r = rand() % NP;
    if (l > r) { int t = l; l = r; r = t; }
    for (int i = 0; i < NP; i++) child[i] = -1;
    for (int i = l; i <= r; i++) child[i] = p1[i];
    int pos = (r + 1) % NP;
    for (int k = 0; k < NP; k++) {
        int gene = p2[(r + 1 + k) % NP];
        if (!contains(child, gene)) {
            child[pos] = gene;
            pos = (pos + 1) % NP;
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < POP; i++) {
        for (int k = 0; k < NP; k++) pop[i][k] = k;
        for (int k = NP - 1; k > 0; k--) {
            int j = rand() % (k + 1);
            int t = pop[i][k]; pop[i][k] = pop[i][j]; pop[i][j] = t;
        }
    }
    for (int k = 0; k < NP; k++) best[k] = pop[0][k];

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++)
            if (makespan(pop[i]) < makespan(best))
                for (int k = 0; k < NP; k++) best[k] = pop[i][k];

        for (int k = 0; k < NP; k++) newPop[0][k] = best[k];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            orderCrossover(pop[p1], pop[p2], newPop[i]);
            if (rand() % 100 < 20) {
                int a = rand() % NP, b = rand() % NP;
                int t = newPop[i][a]; newPop[i][a] = newPop[i][b]; newPop[i][b] = t;
            }
        }
        for (int i = 0; i < POP; i++)
            for (int k = 0; k < NP; k++) pop[i][k] = newPop[i][k];

        if (g % 20 == 0) cout << "Generation " << g << " : makespan = " << makespan(best) << "\n";
    }

    int ms = makespan(best);
    cout << "\nBest product sequence : ";
    for (int k = 0; k < NP; k++) cout << "P" << best[k] + 1 << " ";
    cout << "\n\nProduction Schedule :\n";
    for (int k = 0; k < NP; k++) {
        int p = best[k];
        cout << "  P" << p + 1 << " : ";
        for (int m = 0; m < NM; m++)
            cout << "M" << m + 1 << "[" << startAt[p][m] << "-" << startAt[p][m] + procTime[p][m] << "] ";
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
