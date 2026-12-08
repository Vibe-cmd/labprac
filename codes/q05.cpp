#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

const int N = 9;
string name[N] = {"Reservoir", "J1", "J2", "J3", "J4", "J5", "ResidentialArea", "J7", "J8"};
vector<int> adj[N];
bool visited[N];
int parent[N];

void addPipe(int u, int v) {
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
    if (!visited[dest]) {
        cout << "No path : water cannot reach " << name[dest] << "\n";
        return;
    }
    int path[N], len = 0;
    for (int v = dest; v != -1; v = parent[v]) path[len++] = v;
    for (int i = len - 1; i >= 0; i--) {
        cout << name[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

void dfs(int u) {
    visited[u] = true;
    cout << name[u] << " ";
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (!visited[v]) {
            parent[v] = u;
            dfs(v);
        }
    }
}

void bfs(int src) {
    queue<int> q;
    q.push(src);
    visited[src] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << name[u] << " ";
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

int main() {
    addPipe(0, 1); addPipe(0, 2); addPipe(1, 3); addPipe(2, 4);
    addPipe(3, 5); addPipe(4, 5); addPipe(5, 6); addPipe(7, 8);

    int src = 0, target = 6;

    reset();
    cout << "DFS visited junctions : ";
    dfs(src);
    cout << "\nDFS path : ";
    printPath(target);

    reset();
    cout << "\nBFS visited junctions : ";
    bfs(src);
    cout << "\nBFS path : ";
    printPath(target);

    cout << "\nUnreachable junctions : ";
    bool any = false;
    for (int i = 0; i < N; i++)
        if (!visited[i]) {
            cout << name[i] << " ";
            any = true;
        }
    if (!any) cout << "None";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Junctions are nodes and pipelines are undirected edges (adjacency list).
// Both DFS and BFS are run as a full traversal starting from the Reservoir, so
// every junction connected to it gets visited. If the target (ResidentialArea)
// is visited, a path exists and it is printed using parent[]. Any junction that
// is still unvisited after the traversal belongs to a different connected
// component, so water from the reservoir cannot reach it; J7 and J8 are such an
// isolated pipeline and are reported as unreachable.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What problem is being solved?
//     Connectivity: can water flow from the reservoir to the target junction.
// Q2. How do BFS/DFS check connectivity?
//     If the target is visited during traversal from the source, they are connected.
// Q3. What is a connected component?
//     A maximal set of nodes where every node is reachable from every other.
// Q4. How are unreachable junctions found?
//     After traversal from the reservoir, all nodes still unvisited are unreachable.
// Q5. Why is DFS written recursively?
//     Recursion naturally uses the call stack for backtracking.
// Q6. Why does BFS mark visited when pushing?
//     So a junction is never added twice to the queue.
// Q7. Complexity of the connectivity check?
//     O(V + E).
// Q8. Would the result differ between BFS and DFS?
//     Reachability is the same; the path and visit order may differ.
// Q9. How would you model one-way pipes?
//     Use a directed graph and add edge only u -> v.
// Q10. How do you count the number of components?
//     Run DFS from every unvisited node and count how many times you start.
// Q11. What is an adjacency matrix and when is it preferred?
//     A V x V table of edges; preferred for dense graphs.
// Q12. Can BFS find the path with fewest pipes?
//     Yes, BFS gives the minimum number of edges.
// Q13. What if pipes have capacities?
//     It becomes a max-flow problem (Ford-Fulkerson).
// Q14. What is the stack depth risk of recursive DFS?
//     Very deep graphs can cause stack overflow; use an explicit stack then.
// Q15. Are BFS and DFS complete?
//     Yes, on finite graphs with a visited check.
// Q16. Real-world use of this program?
//     Finding isolated areas after a pipe failure in a water network.
