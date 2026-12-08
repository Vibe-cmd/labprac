#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NS = 10, DAYS = 5, PER_DAY = 3, SLOTS = DAYS * PER_DAY;
const int POP = 50, GEN = 200;
string sub[NS] = {"AI", "CN", "DBMS", "OS", "ML", "TOC", "SE", "CC", "DS", "IOT"};
int conflictPairs[14][2] = {{0,4},{0,2},{1,3},{2,3},{4,8},{5,6},{6,7},{7,9},{1,9},{0,8},{3,5},{2,7},{4,6},{8,9}};

int penalty(vector<int> &c) {
    int p = 0;
    for (auto &cp : conflictPairs) {
        int a = c[cp[0]], b = c[cp[1]];
        if (a == b) p += 100;
        else if (a / PER_DAY == b / PER_DAY) p += 5;
    }
    return p;
}

vector<int> tournament(vector<vector<int>> &pop) {
    vector<int> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return penalty(a) < penalty(b) ? a : b;
}

int main() {
    srand(time(0));
    vector<vector<int>> pop(POP, vector<int>(NS));
    for (auto &c : pop)
        for (int i = 0; i < NS; i++) c[i] = rand() % SLOTS;

    vector<int> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &c : pop)
            if (penalty(c) < penalty(best)) best = c;

        vector<vector<int>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<int> p1 = tournament(pop), p2 = tournament(pop);
            int cut = rand() % NS;
            vector<int> child = p1;
            for (int i = cut; i < NS; i++) child[i] = p2[i];
            for (int i = 0; i < NS; i++)
                if (rand() % 100 < 10) child[i] = rand() % SLOTS;
            next.push_back(child);
        }
        pop = next;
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
    for (auto &cp : conflictPairs)
        if (best[cp[0]] == best[cp[1]]) clashes++;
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
