#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NS = 10, DAYS = 5, PER_DAY = 3, SLOTS = DAYS * PER_DAY;
const int POP = 50, GEN = 200, NCP = 14;
string sub[NS] = {"AI", "CN", "DBMS", "OS", "ML", "TOC", "SE", "CC", "DS", "IOT"};
int conflictPairs[NCP][2] = {{0,4},{0,2},{1,3},{2,3},{4,8},{5,6},{6,7},{7,9},{1,9},{0,8},{3,5},{2,7},{4,6},{8,9}};
int pop[POP][NS], newPop[POP][NS], best[NS];

int penalty(int c[]) {
    int p = 0;
    for (int k = 0; k < NCP; k++) {
        int a = c[conflictPairs[k][0]], b = c[conflictPairs[k][1]];
        if (a == b) p += 100;
        else if (a / PER_DAY == b / PER_DAY) p += 5;
    }
    return p;
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (penalty(pop[a]) < penalty(pop[b])) return a;
    return b;
}

int main() {
    srand(time(0));
    for (int i = 0; i < POP; i++)
        for (int k = 0; k < NS; k++) pop[i][k] = rand() % SLOTS;
    for (int k = 0; k < NS; k++) best[k] = pop[0][k];

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++)
            if (penalty(pop[i]) < penalty(best))
                for (int k = 0; k < NS; k++) best[k] = pop[i][k];

        for (int k = 0; k < NS; k++) newPop[0][k] = best[k];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            int cut = rand() % NS;
            for (int k = 0; k < NS; k++) {
                if (k < cut) newPop[i][k] = pop[p1][k];
                else newPop[i][k] = pop[p2][k];
                if (rand() % 100 < 10) newPop[i][k] = rand() % SLOTS;
            }
        }
        for (int i = 0; i < POP; i++)
            for (int k = 0; k < NS; k++) pop[i][k] = newPop[i][k];

        if (g % 40 == 0) cout << "Generation " << g << " : penalty = " << penalty(best) << "\n";
    }

    cout << "\nOptimised Timetable :\n";
    for (int d = 0; d < DAYS; d++) {
        cout << "  Day " << d + 1 << " : ";
        for (int s = 0; s < PER_DAY; s++) {
            cout << "[S" << s + 1 << ": ";
            for (int i = 0; i < NS; i++)
                if (best[i] == d * PER_DAY + s) cout << sub[i] << " ";
            cout << "] ";
        }
        cout << "\n";
    }

    int clashes = 0;
    for (int k = 0; k < NCP; k++)
        if (best[conflictPairs[k][0]] == best[conflictPairs[k][1]]) clashes++;
    cout << "\nPenalty (fitness) : " << penalty(best) << "\n";
    cout << "Simultaneous conflicts : " << clashes << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// 10 subjects must be placed in 15 slots (5 days x 3 slots). conflictPairs
// lists subjects that share students. A chromosome is an array of 10 integers:
// gene i is the slot of subject i. The fitness is a penalty to be minimised:
// +100 for every conflicting pair placed in the same slot (hard constraint) and
// +5 if a conflicting pair is on the same day (soft constraint, to spread exams
// for students). The GA keeps the best timetable (elitism), selects parents by
// tournament, applies single-point crossover and random-reset mutation (10%
// per gene). After 200 generations the timetable is printed day-wise with the
// penalty and the number of simultaneous conflicts (normally 0).
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is a timetable encoded as a chromosome?
//     An integer array: gene i = time slot assigned to subject i.
// Q2. What is the fitness function?
//     A penalty: 100 per same-slot conflict + 5 per same-day conflict (minimise).
// Q3. Why are hard and soft constraints given different weights?
//     Hard constraints must be satisfied, so they get a much larger penalty.
// Q4. Which crossover is used?
//     Single-point crossover.
// Q5. Why is single-point crossover fine here but not for TSP?
//     Slots may repeat, so any combination is a valid timetable.
// Q6. What is random-reset mutation?
//     Replacing a gene with a random value from its domain.
// Q7. What does a penalty of 0 mean?
//     No conflicts at all, even on the same day.
// Q8. What is the search space size?
//     15^10 possible timetables.
// Q9. What is a penalty function approach?
//     Allowing infeasible solutions but adding cost for constraint violations.
// Q10. How does elitism help here?
//     The best timetable found is never lost.
// Q11. How would you add room capacity?
//     Add a penalty when too many exams share one slot.
// Q12. How is GA different from CSP backtracking for timetabling?
//     GA optimises approximately and handles soft constraints; backtracking finds exact feasible solutions.
// Q13. What is the mutation rate used?
//     10% per gene.
// Q14. What is the effect of population size?
//     Larger populations explore more but take more time.
// Q15. What is convergence in GA?
//     When the population's best fitness stops improving.
// Q16. Why is the result different on each run?
//     GA is stochastic; random initialisation and operators vary.
