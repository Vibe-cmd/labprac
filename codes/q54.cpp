#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 7, ANTS = 15, ITER = 50, MAXE = N * N;
const double ALPHA = 1, BETA = 2, RHO = 0.3, Q = 100;
string name[N] = {"Reservoir", "AreaA", "AreaB", "AreaC", "AreaD", "AreaE", "AreaF"};
double cost[N][N] = {
    {0, 12, 8, 0, 15, 0, 0},
    {12, 0, 6, 10, 0, 0, 14},
    {8, 6, 0, 7, 9, 0, 0},
    {0, 10, 7, 0, 5, 11, 8},
    {15, 0, 9, 5, 0, 6, 0},
    {0, 0, 0, 11, 6, 0, 4},
    {0, 14, 0, 8, 0, 4, 0}
};
double tau[N][N];
int treeU[ANTS][N - 1], treeV[ANTS][N - 1];
double tc[ANTS];
int bestU[N - 1], bestV[N - 1];

double rnd() { return rand() / (double)RAND_MAX; }

int main() {
    srand(time(0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) tau[i][j] = 1.0;
    double bestC = 1e18;

    for (int it = 1; it <= ITER; it++) {
        for (int k = 0; k < ANTS; k++) {
            bool inTree[N] = {false};
            inTree[0] = true;
            tc[k] = 0;
            for (int e = 0; e < N - 1; e++) {
                int candU[MAXE], candV[MAXE], cnt = 0;
                double weight[MAXE], sum = 0;
                for (int u = 0; u < N; u++)
                    for (int v = 0; v < N; v++)
                        if (inTree[u] && !inTree[v] && cost[u][v] > 0) {
                            candU[cnt] = u;
                            candV[cnt] = v;
                            weight[cnt] = pow(tau[u][v], ALPHA) * pow(1.0 / cost[u][v], BETA);
                            sum += weight[cnt];
                            cnt++;
                        }
                double r = rnd() * sum, acc = 0;
                int pick = cnt - 1;
                for (int i = 0; i < cnt; i++) {
                    acc += weight[i];
                    if (acc >= r) { pick = i; break; }
                }
                treeU[k][e] = candU[pick];
                treeV[k][e] = candV[pick];
                tc[k] += cost[candU[pick]][candV[pick]];
                inTree[candV[pick]] = true;
            }
            if (tc[k] < bestC) {
                bestC = tc[k];
                for (int e = 0; e < N - 1; e++) { bestU[e] = treeU[k][e]; bestV[e] = treeV[k][e]; }
            }
        }

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) tau[i][j] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++)
            for (int e = 0; e < N - 1; e++) {
                tau[treeU[k][e]][treeV[k][e]] += Q / tc[k];
                tau[treeV[k][e]][treeU[k][e]] += Q / tc[k];
            }
        if (it % 10 == 0) cout << "Iteration " << it << " : best network cost = " << bestC << "\n";
    }

    cout << "\nOptimised Pipeline Network :\n";
    for (int e = 0; e < N - 1; e++)
        cout << "  " << name[bestU[e]] << " -- " << name[bestV[e]] << " (cost " << cost[bestU[e]][bestV[e]] << ")\n";
    cout << "Total Installation Cost : " << bestC << " lakh\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The reservoir and six residential areas are nodes; cost[u][v] is the cost of
// laying a pipeline between them (0 = not possible). A connected network with
// the lowest total cost is a minimum spanning tree. Each ant grows a tree from
// the reservoir: at every step it looks at all edges joining a node already in
// the tree to a node not yet in the tree, and chooses one by roulette wheel
// with weight tau^ALPHA x (1/cost)^BETA. After N - 1 edges every location is
// connected. Pheromone then evaporates and each ant deposits Q / (tree cost) on
// its edges, so cheap networks are reinforced. The best pipeline network and
// its total installation cost are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What structure connects all locations at minimum cost?
//     A Minimum Spanning Tree (MST).
// Q2. How does an ant build a network?
//     Prim-like growth: repeatedly add a probabilistically chosen edge from the tree to a new node.
// Q3. Why N - 1 edges?
//     A spanning tree on N nodes always has exactly N - 1 edges.
// Q4. What is the heuristic information?
//     1 / installation cost of the pipeline.
// Q5. How is pheromone updated?
//     Evaporate by rho, then each ant adds Q / total cost to its tree edges.
// Q6. Why can't the tree contain a cycle?
//     Edges are only added to nodes not yet in the tree.
// Q7. Which exact algorithms solve MST?
//     Prim's and Kruskal's algorithms.
// Q8. Why use ACO if exact algorithms exist?
//     ACO extends to harder variants (degree limits, capacities, reliability) where exact methods fail.
// Q9. What is a connected network?
//     Every location can be reached from the reservoir.
// Q10. What does a 0 in the cost matrix mean?
//     No pipeline can be laid between those two points.
// Q11. What is the role of alpha and beta?
//     Weight of learned pheromone vs immediate cost information.
// Q12. What does the deposit Q / cost achieve?
//     Cheaper trees add more pheromone to their edges.
// Q13. How would you add redundancy for reliability?
//     Require two disjoint paths to important areas (2-connected network).
// Q14. What is roulette-wheel selection?
//     Pick an edge with probability proportional to its weight.
// Q15. What is the output?
//     The list of pipelines selected and the total installation cost.
// Q16. What is the complexity of one ant's construction?
//     O(N^3) here, scanning all tree-to-non-tree edges for each of N - 1 steps.
