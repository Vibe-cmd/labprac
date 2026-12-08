#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 11, G = 10, POP = 60, GEN = 200;
double px[N] = {50, 20, 80, 10, 60, 90, 30, 70, 40, 15, 85};
double py[N] = {50, 80, 85, 40, 10, 50, 20, 60, 95, 10, 15};
int pop[POP][G], newPop[POP][G], best[G];

double dist(int a, int b) {
    return sqrt((px[a] - px[b]) * (px[a] - px[b]) + (py[a] - py[b]) * (py[a] - py[b]));
}

double routeLength(int r[]) {
    double d = dist(0, r[0]) + dist(r[G - 1], 0);
    for (int i = 0; i < G - 1; i++) d += dist(r[i], r[i + 1]);
    return d;
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (routeLength(pop[a]) < routeLength(pop[b])) return a;
    return b;
}

bool contains(int c[], int gene) {
    for (int i = 0; i < G; i++)
        if (c[i] == gene) return true;
    return false;
}

void orderCrossover(int p1[], int p2[], int child[]) {
    int l = rand() % G, r = rand() % G;
    if (l > r) { int t = l; l = r; r = t; }
    for (int i = 0; i < G; i++) child[i] = -1;
    for (int i = l; i <= r; i++) child[i] = p1[i];
    int pos = (r + 1) % G;
    for (int k = 0; k < G; k++) {
        int gene = p2[(r + 1 + k) % G];
        if (!contains(child, gene)) {
            child[pos] = gene;
            pos = (pos + 1) % G;
        }
    }
}

void swapMutation(int c[]) {
    if (rand() % 100 < 20) {
        int i = rand() % G, j = rand() % G;
        int t = c[i]; c[i] = c[j]; c[j] = t;
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < POP; i++) {
        for (int k = 0; k < G; k++) pop[i][k] = k + 1;
        for (int k = G - 1; k > 0; k--) {
            int j = rand() % (k + 1);
            int t = pop[i][k]; pop[i][k] = pop[i][j]; pop[i][j] = t;
        }
    }
    for (int k = 0; k < G; k++) best[k] = pop[0][k];

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++)
            if (routeLength(pop[i]) < routeLength(best))
                for (int k = 0; k < G; k++) best[k] = pop[i][k];

        for (int k = 0; k < G; k++) newPop[0][k] = best[k];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            orderCrossover(pop[p1], pop[p2], newPop[i]);
            swapMutation(newPop[i]);
        }
        for (int i = 0; i < POP; i++)
            for (int k = 0; k < G; k++) pop[i][k] = newPop[i][k];

        if (g % 20 == 0 || g == 1) {
            double d = routeLength(best);
            cout << "Gen " << g << "\t" << (int)d << "\t";
            for (int b = 0; b < (int)(d / 10); b++) cout << '#';
            cout << "\n";
        }
    }

    cout << "\nBest Route : Warehouse -> ";
    for (int k = 0; k < G; k++) cout << "C" << best[k] << " -> ";
    cout << "Warehouse\n";
    cout << "Minimum Distance : " << routeLength(best) << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Node 0 is the warehouse and nodes 1-10 are customers with (x, y) positions.
// A chromosome is a permutation of the 10 customers (the visiting order); the
// route always starts and ends at the warehouse. Fitness is the total route
// length (smaller is better). The initial population is made of random
// shuffles. Each generation:
//  - the best route is kept unchanged (elitism),
//  - parents are chosen by tournament selection (better of two random routes),
//  - Order Crossover (OX) copies a slice of parent 1 and fills the rest in the
//    order the cities appear in parent 2, so the child is still a valid permutation,
//  - swap mutation exchanges two customers with 20% probability.
// Every 20 generations the best distance is printed with a '#' bar, which acts
// as a text plot of fitness improvement. Finally the best route is shown.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is a Genetic Algorithm?
//     A population-based search inspired by natural selection using selection, crossover and mutation.
// Q2. What is the chromosome here?
//     A permutation of customer numbers giving the visiting order.
// Q3. What is the fitness function?
//     Total travelling distance of the route (minimise).
// Q4. Why can't we use single-point crossover?
//     It can duplicate or lose cities, giving an invalid permutation.
// Q5. How does Order Crossover (OX) work?
//     Copy a segment from parent 1, fill remaining positions with parent 2's cities in order, skipping duplicates.
// Q6. What is swap mutation?
//     Exchanging the positions of two genes; it keeps the permutation valid.
// Q7. What is tournament selection?
//     Pick k random individuals and choose the fittest as a parent.
// Q8. What is elitism?
//     Copying the best individual directly to the next generation so it is never lost.
// Q9. Why is mutation needed?
//     To maintain diversity and avoid premature convergence.
// Q10. What problem is this?
//     The Travelling Salesman Problem (TSP), which is NP-hard.
// Q11. What are the GA parameters used?
//     Population 60, generations 200, mutation rate 20%, tournament size 2.
// Q12. What happens if the mutation rate is too high?
//     The search becomes random and good solutions are destroyed.
// Q13. Does GA guarantee the optimal route?
//     No, it gives a near-optimal solution.
// Q14. How is the fitness improvement plotted?
//     The best distance is printed with a bar of '#' every 20 generations.
// Q15. Name other permutation crossovers.
//     PMX (Partially Mapped), Cycle Crossover (CX), Edge Recombination.
// Q16. What are typical stopping criteria?
//     Fixed generations, no improvement for many generations, or reaching a target fitness.
// Q17. Why is srand(time(0)) used?
//     To get different random numbers on every run.
