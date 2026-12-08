#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NJ = 10, NM = 5, ANTS = 15, ITER = 60;
const double ALPHA = 1, BETA = 1, RHO = 0.3, Q = 20;
int machineOf[NJ] = {0, 1, 2, 0, 3, 4, 1, 2, 3, 4};
int procTime[NJ] = {4, 3, 5, 2, 6, 3, 4, 2, 3, 5};
vector<int> pred[NJ] = {{}, {}, {0}, {1}, {}, {2}, {3, 4}, {}, {5}, {6}};
double tau[NJ + 1][NJ];

double rnd() { return rand() / (double)RAND_MAX; }

int makespan(vector<int> &seq, int finish[]) {
    int freeAt[NM] = {0}, ms = 0;
    for (int j : seq) {
        int start = freeAt[machineOf[j]];
        for (int p : pred[j]) start = max(start, finish[p]);
        finish[j] = start + procTime[j];
        freeAt[machineOf[j]] = finish[j];
        ms = max(ms, finish[j]);
    }
    return ms;
}

int main() {
    srand(time(0));
    for (int i = 0; i <= NJ; i++)
        for (int j = 0; j < NJ; j++) tau[i][j] = 1.0;

    vector<int> best;
    int bestMs = 1e9;

    for (int it = 1; it <= ITER; it++) {
        vector<vector<int>> seqs(ANTS);
        vector<int> ms(ANTS);
        for (int k = 0; k < ANTS; k++) {
            bool done[NJ] = {false};
            int last = NJ;
            for (int s = 0; s < NJ; s++) {
                double prob[NJ], sum = 0;
                for (int j = 0; j < NJ; j++) {
                    bool ready = !done[j];
                    for (int p : pred[j]) if (!done[p]) ready = false;
                    prob[j] = ready ? pow(tau[last][j], ALPHA) * pow(1.0 / procTime[j], BETA) : 0;
                    sum += prob[j];
                }
                double r = rnd() * sum, acc = 0;
                int next = -1;
                for (int j = 0; j < NJ; j++) {
                    if (prob[j] == 0) continue;
                    next = j;
                    acc += prob[j];
                    if (acc >= r) break;
                }
                seqs[k].push_back(next);
                done[next] = true;
                last = next;
            }
            int finish[NJ];
            ms[k] = makespan(seqs[k], finish);
            if (ms[k] < bestMs) { bestMs = ms[k]; best = seqs[k]; }
        }

        for (int i = 0; i <= NJ; i++)
            for (int j = 0; j < NJ; j++) tau[i][j] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++) {
            int last = NJ;
            for (int j : seqs[k]) { tau[last][j] += Q / ms[k]; last = j; }
        }
        if (it % 10 == 0) cout << "Iteration " << it << " : best makespan = " << bestMs << "\n";
    }

    int finish[NJ];
    makespan(best, finish);
    cout << "\nOptimised Job Sequence : ";
    for (int j : best) cout << "J" << j + 1 << " ";
    cout << "\n\nJob\tMachine\tStart\tFinish\n";
    for (int j : best)
        cout << "J" << j + 1 << "\tM" << machineOf[j] + 1 << "\t" << finish[j] - procTime[j] << "\t" << finish[j] << "\n";
    cout << "Minimum Production Time : " << bestMs << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Ten jobs are nodes. Each job runs on a fixed machine (machineOf) for
// procTime units and may depend on other jobs (pred). An ant builds a job
// sequence one job at a time, choosing only among "ready" jobs whose
// predecessors are already placed. The choice probability is
// tau[last][j]^ALPHA x (1/procTime[j])^BETA, so pheromone is learned on
// "job j follows job last" (row NJ is a dummy start node) and shorter jobs are
// preferred by the heuristic. makespan() decodes the sequence: each job starts
// when both its machine is free and all its predecessors are finished. Pheromone
// evaporates and every ant deposits Q / makespan on its sequence edges. The best
// sequence with start/finish times and the minimum production time is printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How are jobs represented in ACO?
//     As nodes; a schedule is a path (sequence) through all job nodes.
// Q2. What does pheromone tau[i][j] mean here?
//     Desirability of scheduling job j right after job i.
// Q3. What is the heuristic information?
//     1 / processing time (shortest processing time first).
// Q4. How are job dependencies handled?
//     Only jobs whose predecessors are already in the sequence can be chosen.
// Q5. How is the schedule decoded from a sequence?
//     Each job starts at max(machine free time, finish time of its predecessors).
// Q6. What is the objective?
//     Minimise makespan (total production time).
// Q7. Why is a dummy start node used?
//     To have pheromone for choosing the first job.
// Q8. How is pheromone deposited?
//     Each ant adds Q / makespan to the edges of its sequence.
// Q9. What is a precedence constraint?
//     A job cannot start before the jobs it depends on finish.
// Q10. What is the SPT rule?
//     Shortest Processing Time first, a common scheduling heuristic.
// Q11. Why combine pheromone with SPT?
//     Pheromone learns from experience; SPT gives an initial sensible bias.
// Q12. What is evaporation rate rho here?
//     0.3: 30% of pheromone is lost each iteration.
// Q13. Can an ant produce an invalid schedule?
//     No, the ready-job rule guarantees all dependencies are respected.
// Q14. How is this different from a GA approach?
//     GA evolves complete sequences; ACO constructs them step by step.
// Q15. What is a topological order?
//     An ordering of jobs where every job comes after all its predecessors.
// Q16. What output does the program give?
//     Best job sequence, start/finish times on machines, and minimum makespan.
