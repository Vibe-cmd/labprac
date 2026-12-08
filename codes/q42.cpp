#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int P = 20, ITER = 50, MONTHS = 12;
const double LAT = 18.5, TMIN = 0, TMAX = 90, PI = 3.14159265;
double decl[MONTHS] = {-20.9, -13.0, -2.4, 9.4, 18.8, 23.1, 21.2, 13.5, 2.2, -9.6, -18.9, -23.0};
double sun[MONTHS] = {160, 170, 200, 205, 210, 150, 120, 125, 145, 165, 155, 150};
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double energy(double tilt) {
    double e = 0;
    for (int m = 0; m < MONTHS; m++) {
        double incidence = (tilt - (LAT - decl[m])) * PI / 180;
        double k = cos(incidence);
        if (k > 0) e += sun[m] * k;
    }
    return e;
}

int main() {
    srand(time(0));
    double x[P], v[P], pbest[P], pbestF[P], gbest = 0, gbestF = -1;

    for (int i = 0; i < P; i++) {
        x[i] = TMIN + rnd() * (TMAX - TMIN);
        v[i] = (rnd() - 0.5) * 10;
        pbest[i] = x[i];
        pbestF[i] = energy(x[i]);
        if (pbestF[i] > gbestF) { gbestF = pbestF[i]; gbest = x[i]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            v[i] = w * v[i] + c1 * rnd() * (pbest[i] - x[i]) + c2 * rnd() * (gbest - x[i]);
            x[i] += v[i];
            if (x[i] < TMIN) x[i] = TMIN;
            if (x[i] > TMAX) x[i] = TMAX;
            double f = energy(x[i]);
            if (f > pbestF[i]) { pbestF[i] = f; pbest[i] = x[i]; }
            if (f > gbestF) { gbestF = f; gbest = x[i]; }
        }
        if (t % 10 == 0) cout << "Iteration " << t << " : tilt = " << gbest << " deg, energy = " << gbestF << "\n";
    }

    double initialTilt = 0;
    cout << "\nInitial tilt " << initialTilt << " deg (flat panel) : energy = " << energy(initialTilt) << " kWh/m2/year\n";
    cout << "Optimal tilt " << gbest << " deg : energy = " << gbestF << " kWh/m2/year\n";
    cout << "Improvement : " << 100 * (gbestF - energy(initialTilt)) / energy(initialTilt) << " %\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Each particle is one candidate tilt angle (a single dimension) limited to
// [0, 90] degrees. For a site at latitude 18.5 N, the sun's declination in each
// month gives the best tilt for that month (latitude - declination). Energy
// collected in a month = monthly sunlight x cos(angle between the panel and the
// ideal angle) and the yearly sum is the fitness (maximise). Particles start at
// random angles; each iteration updates velocity using inertia, pBest and gBest
// terms, moves the particle, clamps it to [0, 90] and updates the bests. The
// program compares the energy of a flat panel (0 deg) with the optimised tilt.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What does a particle represent?
//     A single candidate tilt angle of the solar panel.
// Q2. What is the fitness function?
//     Estimated yearly energy = sum over months of sunlight x cos(incidence angle).
// Q3. What is the incidence angle?
//     The angle between the sun rays and the panel's normal.
// Q4. Why does energy depend on cos(incidence)?
//     Only the perpendicular component of sunlight is absorbed.
// Q5. What is solar declination?
//     The angle of the sun north or south of the equator; it changes through the year.
// Q6. What is the rule of thumb for fixed tilt?
//     Tilt close to the site's latitude.
// Q7. How are tilt limits applied?
//     Positions are clamped to [0, 90] degrees.
// Q8. Why is this a 1-D PSO problem?
//     Only one decision variable: the tilt angle.
// Q9. Could a simpler method solve this?
//     Yes, e.g. trying all angles; PSO is used here to demonstrate the method.
// Q10. What do c1 and c2 represent?
//     Cognitive (own best) and social (swarm best) learning factors.
// Q11. Why compare initial and optimised angles?
//     To show the gain in energy from optimisation.
// Q12. What if monthly sunlight changes?
//     The optimal tilt shifts towards the angles of sunnier months.
// Q13. Why is k > 0 checked?
//     If the sun is behind the panel (cos < 0), no energy is collected.
// Q14. What is seasonal tilt adjustment?
//     Changing panel tilt each season for more energy.
// Q15. How would you add azimuth (direction)?
//     Make each particle 2-D: tilt and azimuth.
// Q16. Does PSO need gradients?
//     No, it only needs fitness values.
