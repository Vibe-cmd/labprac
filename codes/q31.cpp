#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 10, SRC = 0, DST = 9, POP = 30, GEN = 100;
int cost[N][N];
int pop[POP][N], len[POP];
int newPop[POP][N], newLen[POP];
int best[N], bestLen;

void link(int u, int v, int c) { cost[u][v] = cost[v][u] = c; }

int position(int p[], int n, int v) {
    for (int i = 0; i < n; i++)
        if (p[i] == v) return i;
    return -1;
}

bool randomWalk(int p[], int &n) {
    int cur = p[n - 1];
    while (cur != DST) {
        int options[N], cnt = 0;
        for (int v = 0; v < N; v++)
            if (cost[cur][v] && position(p, n, v) == -1)
                options[cnt++] = v;
        if (cnt == 0) return false;
        cur = options[rand() % cnt];
        p[n++] = cur;
    }
    return true;
}

void newPath(int prefix[], int plen, int out[], int &n) {
    while (true) {
        for (int i = 0; i < plen; i++) out[i] = prefix[i];
        n = plen;
        if (randomWalk(out, n)) return;
    }
}

int fitness(int p[], int n) {
    int c = 0;
    for (int i = 0; i + 1 < n; i++) c += cost[p[i]][p[i + 1]];
    return c;
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (fitness(pop[a], len[a]) < fitness(pop[b], len[b])) return a;
    return b;
}

void crossover(int a, int b, int child[], int &n) {
    for (int i = 1; i + 1 < len[a]; i++)
        for (int j = 1; j + 1 < len[b]; j++)
            if (pop[a][i] == pop[b][j] && rand() % 2) {
                n = 0;
                for (int k = 0; k < i; k++) child[n++] = pop[a][k];
                for (int k = j; k < len[b]; k++) {
                    int pos = position(child, n, pop[b][k]);
                    if (pos != -1) n = pos + 1;
                    else child[n++] = pop[b][k];
                }
                return;
            }
    n = len[a];
    for (int k = 0; k < n; k++) child[k] = pop[a][k];
}

int main() {
    srand(time(0));
    link(0, 1, 4); link(0, 2, 2); link(1, 3, 5); link(2, 3, 8); link(2, 4, 10);
    link(3, 5, 2); link(4, 5, 3); link(3, 6, 6); link(5, 7, 4); link(6, 8, 3);
    link(7, 9, 5); link(8, 9, 2); link(4, 7, 7); link(1, 6, 9);

    int start[1] = {SRC};
    for (int i = 0; i < POP; i++) newPath(start, 1, pop[i], len[i]);
    bestLen = len[0];
    for (int k = 0; k < bestLen; k++) best[k] = pop[0][k];

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++)
            if (fitness(pop[i], len[i]) < fitness(best, bestLen)) {
                bestLen = len[i];
                for (int k = 0; k < bestLen; k++) best[k] = pop[i][k];
            }

        newLen[0] = bestLen;
        for (int k = 0; k < bestLen; k++) newPop[0][k] = best[k];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            crossover(p1, p2, newPop[i], newLen[i]);
            if (rand() % 100 < 20) {
                int cut = rand() % (newLen[i] - 1);
                int prefix[N];
                for (int k = 0; k <= cut; k++) prefix[k] = newPop[i][k];
                newPath(prefix, cut + 1, newPop[i], newLen[i]);
            }
        }
        for (int i = 0; i < POP; i++) {
            len[i] = newLen[i];
            for (int k = 0; k < len[i]; k++) pop[i][k] = newPop[i][k];
        }
        if (g % 20 == 0) cout << "Generation " << g << " : best cost = " << fitness(best, bestLen) << "\n";
    }

    cout << "\nOptimised Route : ";
    for (int i = 0; i < bestLen; i++) {
        cout << "R" << best[i];
        if (i + 1 < bestLen) cout << " -> ";
    }
    cout << "\nTotal Routing Cost : " << fitness(best, bestLen) << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Ten routers R0..R9 are connected by links with transmission costs (cost[u][v],
// 0 means no link). A chromosome is a variable-length route: a list of routers
// from the source R0 to the destination R9. Only valid routes are ever created:
// randomPath() extends a route by picking a random linked neighbour that is not
// already on the route, and newPath() retries until the destination is reached.
// Fitness = sum of link costs (minimise). Crossover joins the first part of
// parent 1 with the rest of parent 2 at a router they have in common (and cuts
// out any loop), so the child is still a connected route. Mutation keeps a
// random prefix and regrows the rest randomly. Elitism and tournament selection
// are used. The best route and its total cost are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is a route represented as a chromosome?
//     A sequence of router IDs from source to destination (variable length).
// Q2. How is validity of a route ensured?
//     Every step moves only to a directly linked router not already visited.
// Q3. What is the fitness function?
//     Total transmission cost of all links in the route.
// Q4. How does the crossover work?
//     At a common intermediate router, join parent 1's prefix with parent 2's suffix.
// Q5. Why remove loops after crossover?
//     A repeated router means a cycle, which only adds cost.
// Q6. How does mutation work?
//     Keep a random prefix and generate a new random path from there.
// Q7. Why not use fixed-length binary encoding?
//     Paths have different lengths and most binary strings would be invalid.
// Q8. Which exact algorithm solves this?
//     Dijkstra's shortest path algorithm.
// Q9. Why use GA then?
//     For multi-objective routing (cost, delay, bandwidth) where exact methods are hard.
// Q10. What happens if parents share no router?
//     The child is a copy of parent 1.
// Q11. What is the risk in randomPath()?
//     It can get stuck in a dead end, so newPath() retries.
// Q12. What is elitism?
//     Carrying the best route unchanged to the next generation.
// Q13. What is a feasible solution here?
//     A loop-free path from source to destination using existing links.
// Q14. How would you add delay as an objective?
//     Fitness = w1*cost + w2*delay.
// Q15. Name real routing protocols using shortest paths.
//     OSPF (Dijkstra) and RIP (Bellman-Ford).
// Q16. What does tournament selection do here?
//     Picks the cheaper of two random routes as a parent.
