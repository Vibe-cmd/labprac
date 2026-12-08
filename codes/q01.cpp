#include <iostream>
#include <string>
#include <cmath>
using namespace std;

const int N = 6;
string name[N] = {"S", "A", "B", "C", "D", "G"};
double x[N] = {0, 2, 4, 5, 7, 9};
double y[N] = {0, 3, 0, 4, 1, 3};
double w[N][N];

void addRoad(int u, int v, double t) {
    w[u][v] = t;
    w[v][u] = t;
}

int main() {
    addRoad(0, 1, 4); addRoad(0, 2, 5); addRoad(1, 2, 4); addRoad(1, 3, 4);
    addRoad(2, 3, 6); addRoad(2, 4, 4); addRoad(3, 5, 5); addRoad(4, 5, 3);

    int start = 0, goal = 5;
    double g[N], h[N];
    int parent[N];
    bool open[N] = {false}, closed[N] = {false};

    for (int i = 0; i < N; i++) {
        h[i] = sqrt((x[i] - x[goal]) * (x[i] - x[goal]) + (y[i] - y[goal]) * (y[i] - y[goal]));
        g[i] = 1e9;
        parent[i] = -1;
    }
    g[start] = 0;
    open[start] = true;

    int iter = 1;
    while (true) {
        int cur = -1;
        for (int i = 0; i < N; i++)
            if (open[i] && (cur == -1 || g[i] + h[i] < g[cur] + h[cur]))
                cur = i;

        if (cur == -1) {
            cout << "No route found\n";
            return 0;
        }

        open[cur] = false;
        closed[cur] = true;
        cout << "Iteration " << iter++ << " : Expanded " << name[cur] << "\n";

        if (cur == goal) break;

        for (int v = 0; v < N; v++) {
            if (w[cur][v] > 0 && !closed[v] && g[cur] + w[cur][v] < g[v]) {
                g[v] = g[cur] + w[cur][v];
                parent[v] = cur;
                open[v] = true;
            }
        }

        cout << "  OPEN   : ";
        for (int i = 0; i < N; i++)
            if (open[i]) cout << name[i] << "(f=" << g[i] + h[i] << ") ";
        cout << "\n  CLOSED : ";
        for (int i = 0; i < N; i++)
            if (closed[i]) cout << name[i] << " ";
        cout << "\n";
    }

    string path = name[goal];
    for (int v = parent[goal]; v != -1; v = parent[v])
        path = name[v] + " -> " + path;

    cout << "\nAmbulance Route : " << path << "\n";
    cout << "Total Travel Time : " << g[goal] << " minutes\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The road network is stored as an adjacency matrix w[][] where w[u][v] is the
// travel time in minutes (0 means no road). Every intersection has (x, y) GPS
// coordinates, so the heuristic h(n) is the straight-line (Euclidean) distance
// from n to the accident site G. Road times are never smaller than the
// straight-line distance, so h(n) never overestimates and A* stays optimal.
// A* keeps g(n) = actual cost from S, and always expands the OPEN node with the
// smallest f(n) = g(n) + h(n). The expanded node moves to CLOSED, and each
// neighbour gets a better g value (and parent) if a cheaper road is found.
// OPEN and CLOSED lists are printed after every iteration. When G is expanded,
// the path is rebuilt using the parent array and the total time is g(G).
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is A* search?
//     An informed best-first search that expands the node with least f(n) = g(n) + h(n).
// Q2. What do g(n) and h(n) mean here?
//     g(n) = travel time from S to n so far; h(n) = estimated time from n to G.
// Q3. Which heuristic is used and why?
//     Euclidean distance from GPS coordinates; it is the shortest possible distance.
// Q4. What is an admissible heuristic?
//     One that never overestimates the true cost to reach the goal.
// Q5. What is a consistent (monotone) heuristic?
//     h(n) <= w(n, m) + h(m) for every edge; it implies admissibility.
// Q6. Is A* complete and optimal?
//     Yes, with finite branching, positive edge costs and an admissible heuristic.
// Q7. What is stored in the OPEN list?
//     Generated nodes that are waiting to be expanded.
// Q8. What is stored in the CLOSED list?
//     Nodes already expanded, so they are not expanded again.
// Q9. What happens if h(n) = 0 for all nodes?
//     A* becomes Uniform Cost Search (Dijkstra).
// Q10. What happens if h(n) overestimates?
//     A* may return a non-optimal path but can run faster.
// Q11. Difference between A* and Greedy Best First Search?
//     Greedy uses only h(n); A* uses g(n) + h(n), so A* is optimal.
// Q12. Time and space complexity of A*?
//     Exponential O(b^d) in the worst case; it keeps all generated nodes in memory.
// Q13. Why is a parent array kept?
//     To trace back the final path from G to S.
// Q14. Why is a linear scan used to pick the best node?
//     The graph is small; a priority queue (min-heap) would be used for large graphs.
// Q15. Why is the graph undirected here?
//     Roads can be travelled in both directions, so w[u][v] = w[v][u].
// Q16. Give real-life uses of A*.
//     GPS navigation, games path-finding, robot motion planning.
// Q17. What is the final answer of this program?
//     Route S -> B -> D -> G with total time 12 minutes.
