#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NF = 20, NSAMP = 60, P = 20, ITER = 30;
double X[NSAMP][NF];
int Y[NSAMP];
double w = 0.7, c1 = 1.5, c2 = 1.5, VMAX = 4;

double rnd() { return rand() / (double)RAND_MAX; }

double accuracy(int mask[]) {
    int correct = 0;
    for (int i = 0; i < NSAMP; i++) {
        double bestD = 1e18;
        int pred = 0;
        for (int j = 0; j < NSAMP; j++) {
            if (i == j) continue;
            double d = 0;
            for (int f = 0; f < NF; f++)
                if (mask[f]) d += (X[i][f] - X[j][f]) * (X[i][f] - X[j][f]);
            if (d < bestD) { bestD = d; pred = Y[j]; }
        }
        if (pred == Y[i]) correct++;
    }
    return 100.0 * correct / NSAMP;
}

double fitness(int mask[]) {
    int cnt = 0;
    for (int f = 0; f < NF; f++) cnt += mask[f];
    if (cnt == 0) return 0;
    return accuracy(mask) - 0.5 * cnt;
}

int main() {
    srand(5);
    for (int i = 0; i < NSAMP; i++) {
        Y[i] = i % 2;
        for (int f = 0; f < NF; f++) X[i][f] = rnd() * 3;
        for (int f = 0; f < 4; f++) X[i][f] = Y[i] * 0.8 + rnd() * 1.5;
        X[i][4] = X[i][0] + rnd() * 0.1;
    }
    srand(time(0));

    int x[P][NF], pbest[P][NF], gbest[NF];
    double v[P][NF], pbestF[P], gbestF = -1;

    for (int i = 0; i < P; i++) {
        for (int f = 0; f < NF; f++) {
            x[i][f] = rand() % 2;
            v[i][f] = (rnd() - 0.5) * 2;
            pbest[i][f] = x[i][f];
        }
        pbestF[i] = fitness(x[i]);
        if (pbestF[i] > gbestF) { gbestF = pbestF[i]; for (int f = 0; f < NF; f++) gbest[f] = x[i][f]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int f = 0; f < NF; f++) {
                v[i][f] = w * v[i][f] + c1 * rnd() * (pbest[i][f] - x[i][f]) + c2 * rnd() * (gbest[f] - x[i][f]);
                if (v[i][f] > VMAX) v[i][f] = VMAX;
                if (v[i][f] < -VMAX) v[i][f] = -VMAX;
                double prob = 1.0 / (1.0 + exp(-v[i][f]));
                x[i][f] = rnd() < prob ? 1 : 0;
            }
            double fit = fitness(x[i]);
            if (fit > pbestF[i]) { pbestF[i] = fit; for (int f = 0; f < NF; f++) pbest[i][f] = x[i][f]; }
            if (fit > gbestF) { gbestF = fit; for (int f = 0; f < NF; f++) gbest[f] = x[i][f]; }
        }
        if (t % 10 == 0) cout << "Iteration " << t << " : best fitness = " << gbestF << "\n";
    }

    int all[NF];
    for (int f = 0; f < NF; f++) all[f] = 1;
    int cnt = 0;
    for (int f = 0; f < NF; f++) cnt += gbest[f];

    cout << "\nAll 20 features : accuracy = " << accuracy(all) << "%\n";
    cout << "Selected " << cnt << " features : accuracy = " << accuracy(gbest) << "%\n";
    cout << "Binary vector : ";
    for (int f = 0; f < NF; f++) cout << gbest[f];
    cout << "\nSelected : ";
    for (int f = 0; f < NF; f++)
        if (gbest[f]) cout << "F" << f << " ";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// A synthetic dataset (fixed seed) has 60 samples and 20 features: F0-F3 carry
// class information, F4 is a near copy of F0 (redundant) and F5-F19 are noise.
// Binary PSO is used: each particle is a 0/1 vector of length 20 (1 = feature
// selected). Velocities are real numbers updated with the usual PSO equation
// and limited to [-VMAX, VMAX]. The sigmoid of the velocity gives the
// probability that the bit becomes 1, so each bit is re-sampled every
// iteration. Fitness = leave-one-out 1-NN accuracy on the selected features
// - 0.5 x number of selected features. pBest and gBest are kept as bit vectors.
// Finally accuracy with all features is compared with the selected subset.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Binary PSO?
//     A PSO variant where positions are bits and velocity gives the probability of a 1.
// Q2. How is a position updated in BPSO?
//     x = 1 if rand() < sigmoid(v), else 0.
// Q3. What is the sigmoid function?
//     s(v) = 1 / (1 + e^-v), which maps any value to (0, 1).
// Q4. Why limit velocity to VMAX?
//     So the probability does not get stuck at 0 or 1, keeping some exploration.
// Q5. What does each bit represent?
//     Whether the corresponding feature is selected (1) or not (0).
// Q6. What is the fitness function?
//     1-NN leave-one-out accuracy minus 0.5 per selected feature.
// Q7. Why penalise the number of features?
//     To prefer smaller, simpler subsets with similar accuracy.
// Q8. Which classifier is used?
//     k-Nearest Neighbour with k = 1 and Euclidean distance.
// Q9. Why does accuracy improve after selection?
//     Noisy features distort distances in k-NN; removing them helps.
// Q10. What is leave-one-out cross-validation?
//     Train on n - 1 samples, test on the one left out, repeat for all.
// Q11. Wrapper vs filter feature selection?
//     Wrapper uses a model's performance; filter uses statistics like correlation.
// Q12. How is BPSO different from GA here?
//     BPSO uses velocity and probability; GA uses crossover and mutation.
// Q13. What is the curse of dimensionality?
//     As features increase, data becomes sparse and distances less meaningful.
// Q14. What is the search space size?
//     2^20 subsets.
// Q15. How would you use a different classifier?
//     Replace accuracy() with that classifier's validation accuracy.
// Q16. What does gBest finally contain?
//     The best feature subset found by the swarm.
