#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NS = 8, NT = 4, ANTS = 15, ITER = 40;
const double ALPHA = 1, BETA = 2, RHO = 0.2, Q = 1;
string sub[NS] = {"AI", "CN", "DBMS", "OS", "ML", "TOC", "SE", "DS"};
bool common[NS][NS];
double tau[NS][NT];

double rnd() { return rand() / (double)RAND_MAX; }

void addCommon(int a, int b) { common[a][b] = common[b][a] = true; }

int conflicts(int slot[]) {
    int c = 0;
    for (int i = 0; i < NS; i++)
        for (int j = i + 1; j < NS; j++)
            if (common[i][j] && slot[i] == slot[j]) c++;
    return c;
}

int main() {
    srand(time(0));
    addCommon(0, 4); addCommon(0, 2); addCommon(1, 3); addCommon(2, 3); addCommon(4, 7);
    addCommon(5, 6); addCommon(0, 7); addCommon(3, 5); addCommon(2, 6); addCommon(1, 7);
    addCommon(4, 6); addCommon(0, 1);
    for (int i = 0; i < NS; i++)
        for (int t = 0; t < NT; t++) tau[i][t] = 1.0;

    int best[NS];
    int bestC = 1e9;
    for (int it = 1; it <= ITER; it++) {
        int slot[ANTS][NS], c[ANTS];
        for (int k = 0; k < ANTS; k++) {
            for (int i = 0; i < NS; i++) {
                double prob[NT], sum = 0;
                for (int t = 0; t < NT; t++) {
                    int clash = 0;
                    for (int j = 0; j < i; j++)
                        if (common[i][j] && slot[k][j] == t) clash++;
                    prob[t] = pow(tau[i][t], ALPHA) * pow(1.0 / (1 + clash), BETA);
                    sum += prob[t];
                }
                double r = rnd() * sum, acc = 0;
                slot[k][i] = NT - 1;
                for (int t = 0; t < NT; t++) {
                    acc += prob[t];
                    if (acc >= r) { slot[k][i] = t; break; }
                }
            }
            c[k] = conflicts(slot[k]);
            if (c[k] < bestC) { bestC = c[k]; for (int i = 0; i < NS; i++) best[i] = slot[k][i]; }
        }
        for (int i = 0; i < NS; i++)
            for (int t = 0; t < NT; t++) tau[i][t] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++)
            for (int i = 0; i < NS; i++) tau[i][slot[k][i]] += Q / (1 + c[k]);
        if (it % 10 == 0) cout << "Iteration " << it << " : minimum conflicts = " << bestC << "\n";
    }

    cout << "\nOptimised Examination Timetable :\n";
    for (int t = 0; t < NT; t++) {
        cout << "  Slot " << t + 1 << " : ";
        for (int i = 0; i < NS; i++)
            if (best[i] == t) cout << sub[i] << " ";
        cout << "\n";
    }
    cout << "Conflicts (common students in same slot) : " << bestC << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Eight subjects must be placed in four time slots; common[a][b] = true means
// subjects a and b share students. Pheromone tau[s][t] stores how good it has
// been to put subject s in slot t. Each ant assigns subjects one by one: for
// subject i and slot t it counts clashes with subjects already placed in t and
// uses heuristic eta = 1 / (1 + clashes), so the probability of slot t is
// tau^ALPHA x eta^BETA (roulette wheel). The fitness of a timetable is the
// number of conflicts (common students in the same slot), to be minimised.
// After all ants finish, pheromone evaporates and each ant deposits
// Q / (1 + conflicts) on its (subject, slot) choices. The best timetable found
// is printed slot by slot with its number of conflicts.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is a solution in ACO timetabling?
//     An assignment of every subject to a time slot.
// Q2. Where is pheromone stored?
//     On (subject, slot) pairs: tau[s][t].
// Q3. How does an ant construct a timetable?
//     Assigns each subject a slot by roulette wheel using pheromone and heuristic.
// Q4. What is the heuristic information?
//     1 / (1 + number of clashes with already placed subjects in that slot).
// Q5. What is the fitness function?
//     Number of conflicts (pairs with common students in the same slot).
// Q6. How are simultaneous exams with common students penalised?
//     Each such pair counts as one conflict, lowering the pheromone deposit.
// Q7. How is pheromone updated?
//     Evaporate by rho, then add Q / (1 + conflicts) to each chosen (subject, slot).
// Q8. Why 1 + conflicts in the deposit?
//     Avoids division by zero when a timetable has no conflicts.
// Q9. Which classic problem is this?
//     Graph colouring: subjects are vertices, slots are colours.
// Q10. What does BETA = 2 do here?
//     Strongly discourages choosing a slot that already causes clashes.
// Q11. What is the minimum number of slots needed?
//     The chromatic number of the conflict graph.
// Q12. How would you add room capacity?
//     Penalise slots where total enrolled students exceed room capacity.
// Q13. How does ACO differ from CSP backtracking here?
//     ACO optimises probabilistically and can return minimum-conflict timetables when none are perfect.
// Q14. Why is evaporation necessary?
//     To forget bad assignments and keep exploring.
// Q15. What is a soft constraint example in timetabling?
//     Avoid two exams for the same student on the same day.
// Q16. What does the output show?
//     Subjects in each slot and the number of remaining conflicts.
