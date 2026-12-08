#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

const int N = 8;
string name[N] = {"Pharmacy", "Reception", "Corridor1", "Lift", "Corridor2", "WardA", "WardB", "PatientRoom"};
vector<int> adj[N];
bool visited[N];
int parent[N];
int explored;

void addEdge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

void reset() {
    for (int i = 0; i < N; i++) {
        visited[i] = false;
        parent[i] = -1;
    }
    explored = 0;
}

void printRoute(int dest) {
    int path[N], len = 0;
    for (int v = dest; v != -1; v = parent[v]) path[len++] = v;
    for (int i = len - 1; i >= 0; i--) {
        cout << name[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

void bfs(int src, int dest) {
    queue<int> q;
    q.push(src);
    visited[src] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        explored++;
        cout << name[u] << " ";
        if (u == dest) return;
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }
}

bool dfs(int u, int dest) {
    visited[u] = true;
    explored++;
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
    addEdge(0, 1); addEdge(0, 2); addEdge(1, 3); addEdge(2, 4);
    addEdge(3, 5); addEdge(3, 6); addEdge(4, 6); addEdge(5, 7); addEdge(6, 7);

    int src = 0, dest = 7;

    reset();
    cout << "BFS visited : ";
    bfs(src, dest);
    int bfsCount = explored;
    cout << "\nBFS route   : ";
    printRoute(dest);

    reset();
    cout << "\nDFS visited : ";
    dfs(src, dest);
    int dfsCount = explored;
    cout << "\nDFS route   : ";
    printRoute(dest);

    cout << "\nNodes explored -> BFS : " << bfsCount << ", DFS : " << dfsCount << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Hospital locations (pharmacy, corridors, lift, wards, patient room) are nodes
// of an undirected graph stored as an adjacency list. BFS uses a queue and
// expands locations level by level; DFS uses recursion and goes deep along one
// branch first. Each time a node is taken out for expansion, the counter
// 'explored' is increased, so we can compare how many locations each algorithm
// explored before reaching the patient's room. parent[] stores the previous
// location, and printRoute() walks back from the patient room to build the
// final route for the delivery robot.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is the hospital modelled?
//     As an undirected graph: locations are nodes, connections are edges.
// Q2. Why BFS and DFS for this robot?
//     They are basic uninformed searches to find any/shortest route.
// Q3. What does "nodes explored" mean?
//     The number of nodes removed from the frontier and expanded.
// Q4. Which algorithm explores fewer nodes?
//     It depends on graph shape and neighbour order; DFS can be lucky or unlucky.
// Q5. Which gives the shortest route in hops?
//     BFS, because it explores in increasing order of depth.
// Q6. Why is visited marked when a node is pushed in BFS?
//     To avoid pushing the same node many times into the queue.
// Q7. What is the frontier?
//     The set of generated but not yet expanded nodes (queue for BFS, stack for DFS).
// Q8. What is backtracking in DFS?
//     Returning to the previous node when no unvisited neighbour remains.
// Q9. Time complexity of BFS/DFS?
//     O(V + E).
// Q10. Can DFS get stuck in an infinite loop?
//     Not here, because the visited array prevents revisiting.
// Q11. What would you use if corridors had different lengths?
//     Uniform Cost Search / Dijkstra or A*.
// Q12. What is the difference between tree search and graph search?
//     Graph search remembers visited states; tree search does not.
// Q13. Is BFS memory heavy?
//     Yes, it stores whole levels; DFS stores only the current path.
// Q14. What is Iterative Deepening DFS?
//     Repeated depth-limited DFS combining DFS memory with BFS optimality.
// Q15. How is the final route printed?
//     By following parent[] from the patient room back to the pharmacy and reversing.
// Q16. What happens if the destination is unreachable?
//     The search ends without reaching it and no valid route exists.
