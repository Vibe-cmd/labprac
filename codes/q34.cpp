#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int AREA = 20, MAXS = 10, RADIUS = 4, POP = 40, GEN = 200;

struct Sensor {
    int on, x, y;
};

Sensor pop[POP][MAXS], newPop[POP][MAXS], best[MAXS];

int coverCount(Sensor c[], int px, int py) {
    int k = 0;
    for (int i = 0; i < MAXS; i++) {
        int dx = c[i].x - px, dy = c[i].y - py;
        if (c[i].on && dx * dx + dy * dy <= RADIUS * RADIUS) k++;
    }
    return k;
}

double coverage(Sensor c[]) {
    int covered = 0;
    for (int i = 0; i < AREA; i++)
        for (int j = 0; j < AREA; j++)
            if (coverCount(c, i, j) > 0) covered++;
    return 100.0 * covered / (AREA * AREA);
}

double fitness(Sensor c[]) {
    int used = 0, overlap = 0;
    for (int i = 0; i < MAXS; i++) used += c[i].on;
    for (int i = 0; i < AREA; i++)
        for (int j = 0; j < AREA; j++)
            if (coverCount(c, i, j) > 1) overlap++;
    return coverage(c) - 3 * used - 0.05 * overlap;
}

Sensor randomSensor() {
    Sensor s;
    s.on = rand() % 2;
    s.x = rand() % AREA;
    s.y = rand() % AREA;
    return s;
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (fitness(pop[a]) > fitness(pop[b])) return a;
    return b;
}

int main() {
    srand(time(0));
    for (int k = 0; k < POP; k++)
        for (int i = 0; i < MAXS; i++) pop[k][i] = randomSensor();
    for (int i = 0; i < MAXS; i++) best[i] = pop[0][i];

    for (int g = 1; g <= GEN; g++) {
        for (int k = 0; k < POP; k++)
            if (fitness(pop[k]) > fitness(best))
                for (int i = 0; i < MAXS; i++) best[i] = pop[k][i];

        for (int i = 0; i < MAXS; i++) newPop[0][i] = best[i];
        for (int k = 1; k < POP; k++) {
            int p1 = tournament(), p2 = tournament();
            int cut = rand() % MAXS;
            for (int i = 0; i < MAXS; i++) {
                if (i < cut) newPop[k][i] = pop[p1][i];
                else newPop[k][i] = pop[p2][i];
                if (rand() % 100 < 10) newPop[k][i] = randomSensor();
            }
        }
        for (int k = 0; k < POP; k++)
            for (int i = 0; i < MAXS; i++) pop[k][i] = newPop[k][i];

        if (g % 40 == 0) cout << "Generation " << g << " : coverage = " << coverage(best) << "%\n";
    }

    cout << "\nOptimised sensor positions :\n";
    int used = 0;
    for (int i = 0; i < MAXS; i++)
        if (best[i].on) {
            cout << "  (" << best[i].x << ", " << best[i].y << ")\n";
            used++;
        }
    cout << "Sensors used : " << used << " of " << MAXS << "\n";
    cout << "Coverage : " << coverage(best) << "%\n\n";

    for (int j = AREA - 1; j >= 0; j--) {
        for (int i = 0; i < AREA; i++) {
            bool isS = false;
            for (int k = 0; k < MAXS; k++)
                if (best[k].on && best[k].x == i && best[k].y == j) isS = true;
            if (isS) cout << 'S';
            else if (coverCount(best, i, j) > 0) cout << '+';
            else cout << '.';
        }
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The area is a 20 x 20 grid of points and each sensor covers points within
// RADIUS = 4. A chromosome holds up to 10 sensors; each gene has an on/off bit
// and (x, y) position, so the GA decides both how many sensors to use and where
// to place them. coverage() counts the percentage of grid points covered by at
// least one active sensor. fitness = coverage - 3 x (sensors used) - 0.05 x
// (points covered by more than one sensor), which rewards coverage while
// discouraging extra sensors and unnecessary overlap. The GA uses elitism,
// tournament selection, single-point crossover (on whole sensors) and mutation
// that replaces a sensor with a random one. The final positions, sensors used,
// coverage percentage and an ASCII map (S = sensor, + = covered) are shown.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is the objective of sensor placement?
//     Maximise area coverage while using as few sensors as possible.
// Q2. How is a chromosome represented?
//     A list of sensors, each with an on/off flag and x, y position.
// Q3. Why include an on/off bit?
//     So the GA can choose the number of sensors as well as positions.
// Q4. How is coverage computed?
//     Percentage of grid points within sensing radius of at least one sensor.
// Q5. What is the fitness function?
//     Coverage - 3 x sensors used - 0.05 x overlapping points.
// Q6. Why penalise overlap?
//     Overlapping regions waste sensing capacity.
// Q7. What is the trade-off in this problem?
//     More sensors give more coverage but cost more energy and money.
// Q8. Which crossover is used?
//     Single-point crossover on the sensor list.
// Q9. What does mutation do?
//     Replaces a sensor gene with a new random sensor (position and state).
// Q10. Why use a grid of points?
//     It approximates the continuous area for easy coverage calculation.
// Q11. What is sensing range vs communication range?
//     Sensing = area a sensor monitors; communication = distance it can send data.
// Q12. How would you ensure network connectivity?
//     Add a penalty if sensors are farther apart than communication range.
// Q13. Why is this problem hard?
//     It is a combinatorial covering problem, similar to set cover (NP-hard).
// Q14. What does elitism guarantee?
//     The best layout is never lost between generations.
// Q15. How can you get 100% coverage?
//     Lower the penalty per sensor or increase the radius or maximum sensors.
// Q16. Name another algorithm for this problem.
//     PSO, ACO or simulated annealing.
