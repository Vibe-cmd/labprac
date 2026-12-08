#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIGNALS = 4, POP = 40, GEN = 150, GMIN = 10, GMAX = 60, LOST = 4;
double arrival[SIGNALS] = {0.10, 0.06, 0.15, 0.05};
double saturation = 0.5;
int pop[POP][SIGNALS], newPop[POP][SIGNALS], best[SIGNALS];
int initial[SIGNALS] = {30, 30, 30, 30};

double avgWait(int g[]) {
    double C = SIGNALS * LOST;
    for (int i = 0; i < SIGNALS; i++) C += g[i];
    double wait = 0, total = 0, penalty = 0;
    for (int i = 0; i < SIGNALS; i++) {
        double red = C - g[i];
        wait += arrival[i] * red * red / (2 * C);
        total += arrival[i];
        double extra = arrival[i] * C - saturation * g[i];
        if (extra > 0) penalty += 50 * extra;
    }
    return wait / total + penalty;
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (avgWait(pop[a]) < avgWait(pop[b])) return a;
    return b;
}

int main() {
    srand(time(0));
    for (int k = 0; k < POP; k++)
        for (int i = 0; i < SIGNALS; i++) pop[k][i] = GMIN + rand() % (GMAX - GMIN + 1);
    for (int i = 0; i < SIGNALS; i++) best[i] = pop[0][i];

    for (int g = 1; g <= GEN; g++) {
        for (int k = 0; k < POP; k++)
            if (avgWait(pop[k]) < avgWait(best))
                for (int i = 0; i < SIGNALS; i++) best[i] = pop[k][i];

        for (int i = 0; i < SIGNALS; i++) newPop[0][i] = best[i];
        for (int k = 1; k < POP; k++) {
            int p1 = tournament(), p2 = tournament();
            for (int i = 0; i < SIGNALS; i++) {
                int x = (pop[p1][i] + pop[p2][i]) / 2;
                if (rand() % 100 < 20) x += rand() % 11 - 5;
                if (x < GMIN) x = GMIN;
                if (x > GMAX) x = GMAX;
                newPop[k][i] = x;
            }
        }
        for (int k = 0; k < POP; k++)
            for (int i = 0; i < SIGNALS; i++) pop[k][i] = newPop[k][i];

        if (g % 30 == 0) cout << "Generation " << g << " : avg waiting time = " << avgWait(best) << " s\n";
    }

    cout << "\nSignal\tInitial green\tOptimised green\n";
    for (int i = 0; i < SIGNALS; i++)
        cout << "S" << i + 1 << "\t" << initial[i] << " s\t\t" << best[i] << " s\n";
    cout << "\nAverage waiting time (incl. queue penalty) : initial = " << avgWait(initial)
         << " s, optimised = " << avgWait(best) << " s\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Four signals share one cycle; signal i gets green time g[i] and every phase
// change loses LOST = 4 s, so cycle C = sum(g) + 16. arrival[i] is the vehicle
// arrival rate (veh/s) of each direction and the saturation flow is 0.5 veh/s.
// Average waiting time uses the uniform-delay idea: a vehicle of direction i
// waits about red^2 / (2C) where red = C - g[i]; it is weighted by the arrival
// rates. If the green time is too short to clear the vehicles arriving in one
// cycle (arrival x C > saturation x g) a queue penalty is added (this is why the
// equal 30 s plan scores badly: signal 3 cannot clear its queue). A chromosome is the
// 4 green durations, limited to [10, 60] seconds. The GA uses elitism,
// tournament selection, averaging (arithmetic) crossover and a small random
// +/-5 s mutation, clamping genes to the limits. The optimised timings are
// compared with an initial fixed plan of 30 s for every signal.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What does a chromosome represent?
//     The green duration (seconds) of each of the 4 signals.
// Q2. What is the fitness function?
//     Average vehicle waiting time + penalty for insufficient green (minimise).
// Q3. How are min and max green constraints applied?
//     Genes are clamped to the range [10, 60] after crossover and mutation.
// Q4. What is the cycle length?
//     Sum of all green times plus lost time between phases.
// Q5. Why can't all greens just be minimum?
//     Then queues cannot be cleared; the penalty term grows.
// Q6. Why can't all greens be maximum?
//     The cycle becomes long and red waiting time increases.
// Q7. Which crossover is used?
//     Arithmetic (averaging) crossover suitable for numeric genes.
// Q8. What is the mutation operator?
//     Adds a random value between -5 and +5 seconds with 20% probability.
// Q9. What is saturation flow?
//     The maximum rate at which vehicles can pass during green.
// Q10. Why is heavier traffic given longer green?
//     More vehicles arrive, so more green is needed to serve them.
// Q11. What is Webster's method?
//     A classical formula for optimal cycle length and green split.
// Q12. Why compare with initial timings?
//     To show the improvement achieved by optimisation.
// Q13. Is the GA result exactly optimal?
//     Not guaranteed, but usually near-optimal.
// Q14. How would you handle real-time changes in traffic?
//     Re-run optimisation periodically with updated arrival rates (adaptive control).
// Q15. What is a constraint handling method used here?
//     Clamping (repair) for bounds and penalty for capacity.
// Q16. What is the role of elitism?
//     Keeps the best timing plan through generations.
