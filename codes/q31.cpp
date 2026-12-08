#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

const int N = 10, SRC = 0, DST = 9, POP = 30, GEN = 100;
int cost[N][N];

void link(int u, int v, int c) { cost[u][v] = cost[v][u] = c; }

bool randomPath(int from, vector<int> &path) {
    int cur = from;
    while (cur != DST) {
        vector<int> options;
        for (int v = 0; v < N; v++)
            if (cost[cur][v] && find(path.begin(), path.end(), v) == path.end())
                options.push_back(v);
        if (options.empty()) return false;
        cur = options[rand() % options.size()];
        path.push_back(cur);
    }
    return true;
}

vector<int> newPath(vector<int> prefix) {
    while (true) {
        vector<int> p = prefix;
        if (randomPath(p.back(), p)) return p;
    }
}

int fitness(vector<int> &p) {
    int c = 0;
    for (int i = 0; i + 1 < (int)p.size(); i++) c += cost[p[i]][p[i + 1]];
    return c;
}

vector<int> tournament(vector<vector<int>> &pop) {
    vector<int> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return fitness(a) < fitness(b) ? a : b;
}

vector<int> crossover(vector<int> &p1, vector<int> &p2) {
    for (int i = 1; i + 1 < (int)p1.size(); i++)
        for (int j = 1; j + 1 < (int)p2.size(); j++)
            if (p1[i] == p2[j] && rand() % 2) {
                vector<int> child(p1.begin(), p1.begin() + i);
                for (int k = j; k < (int)p2.size(); k++) {
                    auto it = find(child.begin(), child.end(), p2[k]);
                    if (it != child.end()) child.erase(it + 1, child.end());
                    else child.push_back(p2[k]);
                }
                return child;
            }
    return p1;
}

int main() {
    srand(time(0));
    link(0, 1, 4); link(0, 2, 2); link(1, 3, 5); link(2, 3, 8); link(2, 4, 10);
    link(3, 5, 2); link(4, 5, 3); link(3, 6, 6); link(5, 7, 4); link(6, 8, 3);
    link(7, 9, 5); link(8, 9, 2); link(4, 7, 7); link(1, 6, 9);

    vector<vector<int>> pop;
    for (int i = 0; i < POP; i++) pop.push_back(newPath({SRC}));

    vector<int> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &p : pop)
            if (fitness(p) < fitness(best)) best = p;
        vector<vector<int>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<int> p1 = tournament(pop), p2 = tournament(pop);
            vector<int> child = crossover(p1, p2);
            if (rand() % 100 < 20) {
                int cut = rand() % (child.size() - 1);
                child = newPath(vector<int>(child.begin(), child.begin() + cut + 1));
            }
            next.push_back(child);
        }
        pop = next;
        if (g % 20 == 0) cout << "Generation " << g << " : best cost = " << fitness(best) << "\n";
    }

    cout << "\nOptimised Route : ";
    for (int i = 0; i < (int)best.size(); i++) cout << "R" << best[i] << (i + 1 < (int)best.size() ? " -> " : "\n");
    cout << "Total Routing Cost : " << fitness(best) << "\n";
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
