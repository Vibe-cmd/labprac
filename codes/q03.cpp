#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

const int N = 8;
string name[N] = {"Library", "Admin", "Canteen", "Hostel", "Lab", "Auditorium", "Sports", "SafePoint"};
vector<int> adj[N];
bool visited[N];
int parent[N];

void addCorridor(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

void reset() {
    for (int i = 0; i < N; i++) {
        visited[i] = false;
        parent[i] = -1;
    }
}

void printPath(int dest) {
    int path[N], len = 0;
    for (int v = dest; v != -1; v = parent[v]) path[len++] = v;
    for (int i = len - 1; i >= 0; i--) {
        cout << name[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n  Edges in path : " << len - 1 << "\n";
}

void bfs(int src, int dest) {
    queue<int> q;
    q.push(src);
    visited[src] = true;
    cout << "BFS visit order : ";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << name[u] << " ";
        if (u == dest) break;
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }
    cout << "\nBFS path : ";
    printPath(dest);
}

bool dfs(int u, int dest) {
    visited[u] = true;
    cout << name[u] << " ";
    if (u == dest) return true;
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (!visited[v]) {
            parent[v] = u;
            if (dfs(v, dest)) return true;
        }
    }
    return false;
}

int main() {
    addCorridor(0, 1); addCorridor(0, 2); addCorridor(1, 3); addCorridor(1, 4);
    addCorridor(2, 5); addCorridor(3, 6); addCorridor(4, 6); addCorridor(5, 7);
    addCorridor(6, 7); addCorridor(2, 4);

    int src = 0, dest = 7;
    cout << "Evacuate from " << name[src] << " to " << name[dest] << "\n\n";

    reset();
    bfs(src, dest);

    reset();
    cout << "\nDFS visit order : ";
    dfs(src, dest);
    cout << "\nDFS path : ";
    printPath(dest);

    cout << "\nBFS always gives the path with the minimum number of edges.\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Buildings are graph nodes and corridors are undirected edges stored in an
// adjacency list. BFS uses a queue: it visits all buildings at distance 1, then
// distance 2 and so on, so the first time it reaches the SafePoint the path has
// the fewest corridors. DFS uses recursion (an implicit stack): it goes as deep
// as possible along one branch before backtracking, so its path may be longer.
// Both algorithms store parent[] to rebuild the route from destination back to
// source. The program prints the visit (traversal) sequence and the evacuation
// path for both methods, along with the number of edges, so they can be compared.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is BFS?
//     Breadth First Search explores the graph level by level using a queue.
// Q2. What is DFS?
//     Depth First Search explores one branch fully before backtracking (stack/recursion).
// Q3. Which algorithm gives the shortest path in number of edges?
//     BFS, for unweighted graphs.
// Q4. Why is the graph undirected?
//     Corridors can be walked in both directions.
// Q5. Why is an adjacency list used?
//     It saves memory for sparse graphs and lists neighbours quickly.
// Q6. Why do we need a visited array?
//     To avoid revisiting nodes and getting stuck in cycles.
// Q7. What is the role of the parent array?
//     It records how each node was reached so the path can be traced back.
// Q8. Time complexity of BFS and DFS?
//     O(V + E) for both with an adjacency list.
// Q9. Space complexity of BFS vs DFS?
//     BFS O(b^d) frontier; DFS O(b*m) along the current path.
// Q10. Is DFS complete?
//     Yes on a finite graph with a visited check; not on infinite graphs.
// Q11. Is BFS optimal?
//     Yes, when all edges have equal cost.
// Q12. Are BFS and DFS informed or uninformed searches?
//     Uninformed (blind) searches; they use no heuristic.
// Q13. Which data structure does each use?
//     BFS uses a queue (FIFO), DFS uses a stack (LIFO) or recursion.
// Q14. Why might DFS give a longer evacuation route?
//     It follows the first branch deeply even if a shorter branch exists.
// Q15. Which would you choose for real evacuation?
//     BFS (or Dijkstra/A* if corridors have lengths) for the shortest route.
// Q16. What is the difference between traversal sequence and path?
//     Traversal is every node visited; path is only the nodes from source to goal.
// Q17. Give one more application of BFS.
//     Shortest path in unweighted networks, e.g., social network degrees.
