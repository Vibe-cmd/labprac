#include <iostream>
#include <string>
using namespace std;

const int N = 6;
string name[N] = {"Home", "Mall", "Park", "Station", "Hospital", "Office"};
int w[N][N];
int h[N] = {9, 8, 6, 4, 2, 0};

void addRoad(int u, int v, int d) {
    w[u][v] = d;
    w[v][u] = d;
}

int main() {
    addRoad(0, 1, 1); addRoad(0, 2, 4); addRoad(1, 2, 2); addRoad(1, 3, 5);
    addRoad(1, 4, 12); addRoad(2, 3, 2); addRoad(3, 4, 3); addRoad(3, 5, 6);
    addRoad(4, 5, 3);

    int start = 0, goal = 5;
    int g[N], parent[N];
    bool open[N] = {false}, closed[N] = {false};
    for (int i = 0; i < N; i++) { g[i] = 1e9; parent[i] = -1; }
    g[start] = 0;
    open[start] = true;

    int iter = 1;
    while (true) {
        int cur = -1;
        for (int i = 0; i < N; i++)
            if (open[i] && (cur == -1 || g[i] + h[i] < g[cur] + h[cur]))
                cur = i;
        if (cur == -1) {
            cout << "No route\n";
            return 0;
        }

        open[cur] = false;
        closed[cur] = true;
        cout << "Iteration " << iter++ << " : Expand " << name[cur]
             << " (g=" << g[cur] << ", h=" << h[cur] << ", f=" << g[cur] + h[cur] << ")\n";
        if (cur == goal) break;

        for (int v = 0; v < N; v++)
            if (w[cur][v] && !closed[v] && g[cur] + w[cur][v] < g[v]) {
                g[v] = g[cur] + w[cur][v];
                parent[v] = cur;
                open[v] = true;
            }

        cout << "  OPEN   : ";
        for (int i = 0; i < N; i++)
            if (open[i]) cout << name[i] << "(" << g[i] + h[i] << ") ";
        cout << "\n  CLOSED : ";
        for (int i = 0; i < N; i++)
            if (closed[i]) cout << name[i] << " ";
        cout << "\n";
    }

    string path = name[goal];
    for (int v = parent[goal]; v != -1; v = parent[v])
        path = name[v] + " -> " + path;
    cout << "\nOptimal Route : " << path << "\n";
    cout << "Total Distance : " << g[goal] << " km\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Locations are nodes and roads are weighted edges in the matrix w[][] (km).
// h[] stores the given straight-line distance from each location to the
// destination (Office); these values never overestimate the true road distance.
// A* keeps g = road distance travelled from Home and repeatedly expands the
// OPEN node with minimum f = g + h. The expanded node goes to CLOSED, and every
// neighbour's g is relaxed if a shorter road through the current node is found.
// OPEN (with f values) and CLOSED lists are displayed after each iteration.
// The search stops when the destination is expanded; the route is rebuilt using
// parent[] and g[goal] is the optimal total distance.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is the evaluation function of A*?
//     f(n) = g(n) + h(n).
// Q2. Where does h(n) come from in this problem?
//     The given straight-line distances from each location to the destination.
// Q3. Why is straight-line distance admissible?
//     A road can never be shorter than the straight line between two points.
// Q4. Why does A* stop only when the goal is expanded, not generated?
//     A cheaper path to the goal might still be found before it is expanded.
// Q5. What is relaxation of an edge?
//     Updating g(v) if g(u) + w(u, v) is smaller than the current g(v).
// Q6. Why are closed nodes skipped?
//     With a consistent heuristic their g value is already optimal.
// Q7. What is the difference between A* and Dijkstra?
//     Dijkstra uses only g(n); A* adds h(n) to guide the search to the goal.
// Q8. What is the effect of a better (larger but admissible) heuristic?
//     Fewer nodes are expanded; A* becomes more efficient.
// Q9. What is a dominating heuristic?
//     h2 dominates h1 if h2(n) >= h1(n) for all n and both are admissible.
// Q10. Is A* optimally efficient?
//     Yes, no other optimal algorithm with the same heuristic expands fewer nodes.
// Q11. What data structure is ideal for the OPEN list?
//     A min-priority queue keyed on f(n).
// Q12. What is the main drawback of A*?
//     High memory usage since all generated nodes are stored.
// Q13. Name memory-bounded variants of A*.
//     IDA* and SMA*.
// Q14. What is the meaning of f(n) of a node?
//     Estimated cost of the cheapest solution passing through n.
// Q15. How are ties in f handled here?
//     The node with the smaller index is chosen first.
// Q16. Why are the roads stored in both w[u][v] and w[v][u]?
//     Roads are two-way, so the graph is undirected.
