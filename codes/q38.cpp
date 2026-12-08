#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NS = 5, D = 2 * NS, P = 30, ITER = 100;
const double AREA = 50, R = 9;
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double coverage(double s[]) {
    int covered = 0;
    for (int i = 0; i < AREA; i++)
        for (int j = 0; j < AREA; j++)
            for (int k = 0; k < NS; k++) {
                double dx = s[2 * k] - i, dy = s[2 * k + 1] - j;
                if (dx * dx + dy * dy <= R * R) { covered++; break; }
            }
    return 100.0 * covered / (AREA * AREA);
}

int main() {
    srand(time(0));
    double x[P][D], v[P][D], pbest[P][D], pbestF[P], gbest[D], gbestF = -1;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < D; d++) {
            x[i][d] = rnd() * AREA;
            v[i][d] = (rnd() - 0.5) * 5;
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = coverage(x[i]);
        if (pbestF[i] > gbestF) { gbestF = pbestF[i]; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
    }
    double initial = gbestF;

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < D; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > AREA) x[i][d] = AREA;
            }
            double f = coverage(x[i]);
            if (f > pbestF[i]) { pbestF[i] = f; for (int d = 0; d < D; d++) pbest[i][d] = x[i][d]; }
            if (f > gbestF) { gbestF = f; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
        }
        if (t % 20 == 0) cout << "Iteration " << t << " : coverage = " << gbestF << "%\n";
    }

    cout << "\nOptimised sensor positions :\n";
    for (int k = 0; k < NS; k++)
        cout << "  Sensor " << k + 1 << " : (" << gbest[2 * k] << ", " << gbest[2 * k + 1] << ")\n";
    cout << "Coverage : initial best = " << initial << "%, optimised = " << gbestF << "%\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The area is 50 x 50 and there are 5 sensors with sensing radius 9. A particle
// is a vector of 10 numbers: (x1, y1, x2, y2, ..., x5, y5), the coordinates of
// all sensors. coverage() checks every integer grid point of the area and counts
// it as covered if it lies within radius R of any sensor; the percentage of
// covered points is the fitness (maximise). Particles start at random positions
// with random velocities. Each iteration applies the PSO velocity and position
// update, keeps coordinates inside the area (boundary constraint by clamping),
// and updates pBest and gBest. The best sensor positions and the coverage
// before and after optimisation are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What does one particle represent?
//     The coordinates of all 5 sensors (10 dimensions).
// Q2. What is the fitness function?
//     Percentage of the area covered by at least one sensor.
// Q3. Is this maximisation or minimisation?
//     Maximisation of coverage.
// Q4. How are boundary constraints applied?
//     Coordinates are clamped between 0 and 50 after each move.
// Q5. How is coverage calculated?
//     By checking grid points against each sensor's sensing circle.
// Q6. Why use grid points instead of exact area?
//     Overlapping circles are hard to compute exactly; sampling is simple.
// Q7. What is the maximum possible coverage of 5 circles?
//     5 x pi x 9^2 = about 1272 of 2500 units, about 51%, if no overlap and fully inside.
// Q8. Why do sensors spread apart?
//     Overlap wastes coverage, so the best positions minimise overlap.
// Q9. What is the PSO velocity equation?
//     v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x).
// Q10. What do c1 and c2 control?
//     Attraction toward the particle's own best and the swarm's best.
// Q11. What happens near the boundary?
//     Part of the sensing circle falls outside the area and does not count.
// Q12. How would you add obstacles?
//     Exclude blocked grid points or penalise sensors placed on them.
// Q13. Why compare initial and optimised coverage?
//     To show the improvement gained by PSO.
// Q14. What is a WSN?
//     Wireless Sensor Network: many small sensors monitoring an area.
// Q15. What is the computational cost per fitness evaluation?
//     Grid points x sensors = 2500 x 5 distance checks.
// Q16. Name a variant of PSO for better convergence.
//     PSO with linearly decreasing inertia weight or constriction factor.
