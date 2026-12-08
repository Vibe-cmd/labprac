#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

const int N = 11, POP = 60, GEN = 200;
double px[N] = {50, 20, 80, 10, 60, 90, 30, 70, 40, 15, 85};
double py[N] = {50, 80, 85, 40, 10, 50, 20, 60, 95, 10, 15};

double dist(int a, int b) {
    return sqrt((px[a] - px[b]) * (px[a] - px[b]) + (py[a] - py[b]) * (py[a] - py[b]));
}

double routeLength(vector<int> &r) {
    double d = dist(0, r[0]) + dist(r.back(), 0);
    for (int i = 0; i + 1 < (int)r.size(); i++) d += dist(r[i], r[i + 1]);
    return d;
}

vector<int> tournament(vector<vector<int>> &pop) {
    vector<int> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return routeLength(a) < routeLength(b) ? a : b;
}

vector<int> orderCrossover(vector<int> &p1, vector<int> &p2) {
    int n = p1.size();
    int l = rand() % n, r = rand() % n;
    if (l > r) swap(l, r);
    vector<int> child(n, -1);
    for (int i = l; i <= r; i++) child[i] = p1[i];
    int pos = (r + 1) % n;
    for (int k = 0; k < n; k++) {
        int gene = p2[(r + 1 + k) % n];
        if (find(child.begin(), child.end(), gene) == child.end()) {
            child[pos] = gene;
            pos = (pos + 1) % n;
        }
    }
    return child;
}

void swapMutation(vector<int> &c) {
    if (rand() % 100 < 20) swap(c[rand() % c.size()], c[rand() % c.size()]);
}

int main() {
    srand(time(0));
    vector<vector<int>> pop(POP);
    for (int i = 0; i < POP; i++) {
        for (int c = 1; c < N; c++) pop[i].push_back(c);
        for (int k = N - 2; k > 0; k--) swap(pop[i][k], pop[i][rand() % (k + 1)]);
    }

    vector<int> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &r : pop)
            if (routeLength(r) < routeLength(best)) best = r;

        vector<vector<int>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<int> p1 = tournament(pop), p2 = tournament(pop);
            vector<int> child = orderCrossover(p1, p2);
            swapMutation(child);
            next.push_back(child);
        }
        pop = next;

        if (g % 20 == 0 || g == 1) {
            double d = routeLength(best);
            cout << "Gen " << g << "\t" << (int)d << "\t" << string((int)(d / 10), '#') << "\n";
        }
    }

    cout << "\nBest Route : Warehouse -> ";
    for (int c : best) cout << "C" << c << " -> ";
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
