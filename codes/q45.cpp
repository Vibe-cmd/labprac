#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 10, SRC = 0, DST = 9, P = 30, ITER = 100;
int cost[N][N], delay[N][N];
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

void link(int u, int v, int c, int d) {
    cost[u][v] = cost[v][u] = c;
    delay[u][v] = delay[v][u] = d;
}

vector<int> decode(double pr[]) {
    vector<int> path = {SRC};
    bool used[N] = {false};
    used[SRC] = true;
    int cur = SRC;
    while (cur != DST) {
        int next = -1;
        for (int v = 0; v < N; v++)
            if (cost[cur][v] && !used[v] && (next == -1 || pr[v] > pr[next])) next = v;
        if (next == -1) return path;
        used[next] = true;
        path.push_back(next);
        cur = next;
    }
    return path;
}

double fitness(double pr[]) {
    vector<int> p = decode(pr);
    if (p.back() != DST) return 1e6;
    double f = 0;
    for (int i = 0; i + 1 < (int)p.size(); i++) f += cost[p[i]][p[i + 1]] + 0.5 * delay[p[i]][p[i + 1]];
    return f;
}

int main() {
    srand(time(0));
    link(0, 1, 4, 2); link(0, 2, 2, 5); link(1, 3, 5, 1); link(2, 3, 8, 2); link(2, 4, 10, 1);
    link(3, 5, 2, 3); link(4, 5, 3, 2); link(3, 6, 6, 2); link(5, 7, 4, 1); link(6, 8, 3, 4);
    link(7, 9, 5, 2); link(8, 9, 2, 1); link(4, 7, 7, 3); link(1, 6, 9, 1);

    double x[P][N], v[P][N], pbest[P][N], pbestF[P], gbest[N], gbestF = 1e18;
    for (int i = 0; i < P; i++) {
        for (int d = 0; d < N; d++) { x[i][d] = rnd(); v[i][d] = 0; pbest[i][d] = x[i][d]; }
        pbestF[i] = fitness(x[i]);
        if (pbestF[i] < gbestF) { gbestF = pbestF[i]; for (int d = 0; d < N; d++) gbest[d] = x[i][d]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < N; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > 1) x[i][d] = 1;
            }
            double f = fitness(x[i]);
            if (f < pbestF[i]) { pbestF[i] = f; for (int d = 0; d < N; d++) pbest[i][d] = x[i][d]; }
            if (f < gbestF) { gbestF = f; for (int d = 0; d < N; d++) gbest[d] = x[i][d]; }
        }
        if (t % 20 == 0) cout << "Iteration " << t << " : best fitness = " << gbestF << "\n";
    }

    vector<int> best = decode(gbest);
    int c = 0, d = 0;
    cout << "\nBest Routing Path : ";
    for (int i = 0; i < (int)best.size(); i++) {
        cout << "R" << best[i] << (i + 1 < (int)best.size() ? " -> " : "\n");
        if (i + 1 < (int)best.size()) { c += cost[best[i]][best[i + 1]]; d += delay[best[i]][best[i + 1]]; }
    }
    cout << "Transmission cost = " << c << ", Delay = " << d << " ms, Fitness = " << gbestF << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Ten routers are linked with a transmission cost and a delay for each link.
// PSO works on continuous numbers, so a priority-based encoding is used: a
// particle holds one priority value (0 to 1) for each router. decode() builds a
// path from the source: at every router it moves to the unvisited neighbour
// with the highest priority, until the destination is reached. Because only
// existing links are followed, every decoded path is valid; if it gets stuck in
// a dead end the fitness is a huge penalty. Fitness = sum over links of
// (cost + 0.5 x delay), minimised. Standard PSO velocity/position updates with
// clamping to [0, 1] and pBest/gBest tracking are applied. The best path, its
// cost, delay and fitness are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How can PSO represent a path?
//     Priority-based encoding: each router has a priority used to build the path.
// Q2. How is the path decoded from a particle?
//     From the current router, go to the unvisited neighbour with the highest priority.
// Q3. How is validity ensured?
//     Only existing links are followed and no router is visited twice.
// Q4. What if decoding reaches a dead end?
//     The particle gets a very large fitness (penalty).
// Q5. What is the fitness function?
//     Total cost + 0.5 x total delay of the path.
// Q6. Why combine cost and delay?
//     Good routing should be cheap and fast; weights express their importance.
// Q7. What is the range of each dimension?
//     0 to 1 (priority value), enforced by clamping.
// Q8. What are pBest and gBest?
//     Best priority vectors found by each particle and by the swarm.
// Q9. Which classic algorithm solves single-metric shortest path?
//     Dijkstra's algorithm.
// Q10. Why use PSO for routing?
//     For multi-objective or dynamic routing where exact methods are complex.
// Q11. What is the dimension of each particle?
//     10, one priority per router.
// Q12. Is every particle decoded into a unique path?
//     No, many different priority vectors decode to the same path.
// Q13. What is QoS routing?
//     Routing that satisfies quality-of-service limits such as delay or bandwidth.
// Q14. How would you add bandwidth constraints?
//     Skip links with insufficient bandwidth while decoding.
// Q15. What happens if the weight on delay increases?
//     Paths with lower delay are preferred even if they cost more.
// Q16. What is the output?
//     The best router path with its transmission cost, delay and fitness.
