#include <iostream>
#include <string>
using namespace std;

const int N = 7;
string name[N] = {"Hotel", "Museum", "Fort", "Lake", "Temple", "Garden", "Beach"};
int w[N][N];
int h[N] = {11, 8, 8, 5, 4, 2, 0};

void addRoad(int u, int v, int d) {
    w[u][v] = d;
    w[v][u] = d;
}

int main() {
    addRoad(0, 1, 3); addRoad(0, 2, 5); addRoad(1, 2, 1); addRoad(1, 3, 4);
    addRoad(2, 4, 6); addRoad(3, 4, 2); addRoad(3, 5, 7); addRoad(4, 6, 4);
    addRoad(5, 6, 2);

    int start = 0, goal = 6;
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
        cout << "Iteration " << iter++ << " : Visit " << name[cur]
             << " (f = " << g[cur] << " + " << h[cur] << " = " << g[cur] + h[cur] << ")\n";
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
    cout << "\nRecommended Route : " << path << "\n";
    cout << "Total Distance : " << g[goal] << " km\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Tourist spots are nodes and roads are weighted edges (km) in w[][]. The array
// h[] holds the estimated straight-line distance from each spot to the
// destination (Beach). Starting from the Hotel, A* always visits the OPEN spot
// with the smallest f = g + h, where g is the distance already travelled. After
// visiting, the spot is put in CLOSED and its neighbours' distances are updated
// if a shorter road is found. The OPEN and CLOSED lists are printed every
// iteration. When the Beach is visited, the parent chain gives the recommended
// route and g gives the total distance.
//
// ============================ VIVA QUESTIONS ============================
// Q1. Why is A* suitable for route recommendation?
//     It finds the shortest route while exploring fewer places than blind search.
// Q2. What is the start and goal state?
//     Start = Hotel, Goal = Beach.
// Q3. What is the path cost function g(n)?
//     Total road distance from the Hotel to spot n.
// Q4. What does the heuristic estimate?
//     The remaining straight-line distance from spot n to the Beach.
// Q5. Why must h(goal) be 0?
//     Zero distance remains once the goal is reached.
// Q6. What makes A* optimal here?
//     The heuristic is admissible and consistent.
// Q7. What would Greedy Best First Search do differently?
//     It would choose only by h(n) and may return a longer route.
// Q8. Why is A* called an informed search?
//     It uses problem-specific knowledge (the heuristic).
// Q9. Can a node be in both OPEN and CLOSED?
//     No; once expanded it moves from OPEN to CLOSED.
// Q10. What does the parent array give?
//     The previous spot on the best known route to each spot.
// Q11. What is the complexity with a binary heap?
//     O(E log V) on an explicit graph like this.
// Q12. Why is f printed as g + h?
//     To show how the actual and estimated costs combine.
// Q13. What happens if two spots have the same f?
//     Any can be chosen; here the lower index wins the tie.
// Q14. How can traffic be included?
//     Use travel time instead of distance as edge weight.
// Q15. Can A* handle negative edge weights?
//     No, A* assumes non-negative costs.
// Q16. Give one difference between OPEN and CLOSED.
//     OPEN = frontier (to be expanded); CLOSED = already expanded.
