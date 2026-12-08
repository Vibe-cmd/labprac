#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int AREA = 20, MAXS = 10, RADIUS = 4, POP = 40, GEN = 200;

struct Sensor { int on, x, y; };

int coverCount(vector<Sensor> &c, int px, int py) {
    int k = 0;
    for (Sensor s : c)
        if (s.on && (s.x - px) * (s.x - px) + (s.y - py) * (s.y - py) <= RADIUS * RADIUS) k++;
    return k;
}

double coverage(vector<Sensor> &c) {
    int covered = 0;
    for (int i = 0; i < AREA; i++)
        for (int j = 0; j < AREA; j++)
            if (coverCount(c, i, j) > 0) covered++;
    return 100.0 * covered / (AREA * AREA);
}

double fitness(vector<Sensor> &c) {
    int used = 0, overlap = 0;
    for (Sensor s : c) used += s.on;
    for (int i = 0; i < AREA; i++)
        for (int j = 0; j < AREA; j++)
            if (coverCount(c, i, j) > 1) overlap++;
    return coverage(c) - 3 * used - 0.05 * overlap;
}

Sensor randomSensor() { return {rand() % 2, rand() % AREA, rand() % AREA}; }

vector<Sensor> tournament(vector<vector<Sensor>> &pop) {
    vector<Sensor> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return fitness(a) > fitness(b) ? a : b;
}

int main() {
    srand(time(0));
    vector<vector<Sensor>> pop(POP, vector<Sensor>(MAXS));
    for (auto &c : pop)
        for (auto &s : c) s = randomSensor();

    vector<Sensor> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &c : pop)
            if (fitness(c) > fitness(best)) best = c;
        vector<vector<Sensor>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<Sensor> p1 = tournament(pop), p2 = tournament(pop);
            int cut = rand() % MAXS;
            vector<Sensor> child = p1;
            for (int i = cut; i < MAXS; i++) child[i] = p2[i];
            for (auto &s : child)
                if (rand() % 100 < 10) s = randomSensor();
            next.push_back(child);
        }
        pop = next;
        if (g % 40 == 0) cout << "Generation " << g << " : coverage = " << coverage(best) << "%\n";
    }

    cout << "\nOptimised sensor positions :\n";
    int used = 0;
    for (Sensor s : best)
        if (s.on) { cout << "  (" << s.x << ", " << s.y << ")\n"; used++; }
    cout << "Sensors used : " << used << " of " << MAXS << "\n";
    cout << "Coverage : " << coverage(best) << "%\n\n";

    for (int j = AREA - 1; j >= 0; j--) {
        for (int i = 0; i < AREA; i++) {
            bool isS = false;
            for (Sensor s : best) if (s.on && s.x == i && s.y == j) isS = true;
            cout << (isS ? 'S' : coverCount(best, i, j) ? '+' : '.');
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
