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
    int parent[N];
    bool open[N] = {false}, closed[N] = {false};
    for (int i = 0; i < N; i++) parent[i] = -1;
    open[start] = true;

    int iter = 1;
    bool found = false;
    while (true) {
        int cur = -1;
        for (int i = 0; i < N; i++)
            if (open[i] && (cur == -1 || h[i] < h[cur]))
                cur = i;
        if (cur == -1) break;

        open[cur] = false;
        closed[cur] = true;
        cout << "Step " << iter++ << " : Visit " << name[cur] << " (h=" << h[cur] << ")\n";
        if (cur == goal) { found = true; break; }

        for (int v = 0; v < N; v++)
            if (w[cur][v] && !closed[v] && !open[v]) {
                parent[v] = cur;
                open[v] = true;
            }

        cout << "  OPEN : ";
        for (int i = 0; i < N; i++)
            if (open[i]) cout << name[i] << "(" << h[i] << ") ";
        cout << "\n";
    }

    if (!found) {
        cout << "No route\n";
        return 0;
    }

    int total = 0;
    string path = name[goal];
    for (int v = goal; parent[v] != -1; v = parent[v]) {
        total += w[parent[v]][v];
        path = name[parent[v]] + " -> " + path;
    }
    cout << "\nRecommended Route : " << path << "\n";
    cout << "Total Distance : " << total << " km\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The same city map is stored as a weighted adjacency matrix and h[] gives the
// straight-line distance of every spot from the destination (Beach). Greedy
// Best First Search always visits the OPEN spot that looks closest to the goal,
// i.e. the one with the smallest h(n); it completely ignores the distance
// already travelled. Each visited spot goes to CLOSED and its new neighbours are
// added to OPEN with their parent recorded. When the Beach is reached the route
// is traced back through parent[] and its real distance is added up. Because it
// ignores g(n), the route found may not be the shortest one.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Greedy Best First Search?
//     An informed search that expands the node with the lowest h(n).
// Q2. What is its evaluation function?
//     f(n) = h(n).
// Q3. Is Greedy BFS optimal?
//     No, it can return a longer route because it ignores path cost.
// Q4. Is Greedy BFS complete?
//     Complete in finite graphs with a visited check; it can loop without one.
// Q5. Why is it called "greedy"?
//     It always picks what looks best right now (closest to goal).
// Q6. Compare Greedy BFS and A*.
//     A* uses g + h and is optimal; greedy uses only h and is faster but not optimal.
// Q7. Time complexity of Greedy BFS?
//     O(b^m) in the worst case, m = maximum depth.
// Q8. When does greedy search perform very well?
//     When the heuristic is accurate, it goes almost straight to the goal.
// Q9. What is a heuristic function?
//     A function estimating the cost from a state to the nearest goal.
// Q10. Why is a node added to OPEN only once here?
//     Greedy does not update path costs, so re-adding gives no benefit.
// Q11. How is the total distance calculated?
//     By summing edge weights along the parent chain from goal to start.
// Q12. Give a case where greedy gives a poor route.
//     When a node close to the goal is reached only through a very long road.
// Q13. What is the difference between Best First Search and BFS?
//     Best First uses a heuristic priority; BFS uses a FIFO queue.
// Q14. Which data structure suits OPEN?
//     A min-priority queue ordered by h(n).
// Q15. Real-life use of Greedy Best First Search?
//     Quick approximate routing, games and puzzle solvers.
// Q16. What does h(Beach) = 0 mean?
//     The goal has zero estimated distance remaining.
