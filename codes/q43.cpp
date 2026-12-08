#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int P = 20, D = 4, ITER = 50;
double lo[D] = {-4, 1, 4, 4};
double hi[D] = {-0.3, 4, 8, 7};
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double validationAccuracy(double x[]) {
    double logLr = x[0];
    int layers = (int)round(x[1]);
    int logNeurons = (int)round(x[2]);
    int logBatch = (int)round(x[3]);
    double acc = 95;
    acc -= 6 * pow(logLr + 2.5, 2);
    acc -= 2 * pow(layers - 2.5, 2);
    acc -= 1.5 * pow(logNeurons - 6.5, 2);
    acc -= 1.0 * pow(logBatch - 5, 2);
    return acc;
}

void show(double x[]) {
    cout << "lr=" << pow(10, x[0]) << ", hidden layers=" << (int)round(x[1])
         << ", neurons=" << (int)pow(2, round(x[2])) << ", batch=" << (int)pow(2, round(x[3]))
         << " -> validation accuracy " << validationAccuracy(x) << "%\n";
}

int main() {
    srand(time(0));
    double x[P][D], v[P][D], pbest[P][D], pbestF[P], gbest[D], gbestF = -1e18;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < D; d++) {
            x[i][d] = lo[d] + rnd() * (hi[d] - lo[d]);
            v[i][d] = 0;
            pbest[i][d] = x[i][d];
        }
        pbestF[i] = validationAccuracy(x[i]);
        if (pbestF[i] > gbestF) { gbestF = pbestF[i]; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < D; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < lo[d]) x[i][d] = lo[d];
                if (x[i][d] > hi[d]) x[i][d] = hi[d];
            }
            double f = validationAccuracy(x[i]);
            if (f > pbestF[i]) { pbestF[i] = f; for (int d = 0; d < D; d++) pbest[i][d] = x[i][d]; }
            if (f > gbestF) { gbestF = f; for (int d = 0; d < D; d++) gbest[d] = x[i][d]; }
        }
        if (t % 10 == 0) cout << "Iteration " << t << " : best validation accuracy = " << gbestF << "%\n";
    }

    double before[D] = {-1, 1, 4, 7};
    cout << "\nBEFORE (default setting) : ";
    show(before);
    cout << "AFTER  (PSO optimised)   : ";
    show(gbest);
    return 0;
}

// ============================ EXPLANATION ============================
// A particle is a 4-D point: log10(learning rate), number of hidden layers,
// log2(neurons) and log2(batch size). Logarithms are used because these
// hyperparameters are naturally searched on powers of 10 or 2; layers, neurons
// and batch size are rounded to valid integers when evaluated. In a real
// project the fitness would come from training the network and measuring
// validation accuracy; to keep the lab program fast, validationAccuracy() is a
// formula that imitates typical behaviour (best around lr = 0.003, 2-3 layers,
// ~90 neurons, batch 32). PSO initialises particles randomly within bounds,
// updates velocities using pBest and gBest, clamps positions to the bounds and
// keeps the best combination. A default setting (before) is compared with the
// optimised one (after).
//
// ============================ VIVA QUESTIONS ============================
// Q1. Which hyperparameters are optimised?
//     Learning rate, number of hidden layers, neurons per layer and batch size.
// Q2. How is a particle represented?
//     4 real values: log10(lr), layers, log2(neurons), log2(batch).
// Q3. Why use log scale for learning rate?
//     Good values span several orders of magnitude (0.0001 to 0.5).
// Q4. How are integer hyperparameters handled in PSO?
//     Positions are continuous and rounded when evaluated.
// Q5. What is the fitness function?
//     Validation accuracy (maximise) of the model with those hyperparameters.
// Q6. Why is a formula used instead of real training?
//     Real training is slow; the formula simulates validation accuracy for the lab exam.
// Q7. What is validation loss?
//     Error on the validation set; can be used instead of accuracy (minimise).
// Q8. How are bounds enforced?
//     Positions are clamped to [lo, hi] for each dimension.
// Q9. What is the difference between PSO and grid search?
//     Grid search tries all combinations; PSO moves particles toward promising regions.
// Q10. What is pBest/gBest here?
//     Best hyperparameters found by one particle / by the entire swarm.
// Q11. What happens with too many hidden layers?
//     Overfitting and vanishing gradients; accuracy can drop.
// Q12. What happens with too few neurons?
//     Underfitting: the model cannot learn the patterns.
// Q13. Why compare before and after?
//     To show how much tuning improved model performance.
// Q14. What is early stopping?
//     Stop training when validation loss stops improving.
// Q15. What is the bias-variance trade-off?
//     Simple models have high bias; complex models have high variance.
// Q16. Name another metaheuristic for tuning.
//     Genetic Algorithm or Bayesian optimisation.
