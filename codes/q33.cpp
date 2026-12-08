#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int POP = 20, GEN = 30, G = 4;
double lrList[5] = {0.0001, 0.001, 0.01, 0.1, 0.5};
int layerList[4] = {1, 2, 3, 4};
int neuronList[5] = {16, 32, 64, 128, 256};
int batchList[4] = {16, 32, 64, 128};
int geneSize[G] = {5, 4, 5, 4};
int pop[POP][G], newPop[POP][G], best[G];

double log2Of(double x) { return log(x) / log(2.0); }

double validationAccuracy(int c[]) {
    double lr = lrList[c[0]];
    int layers = layerList[c[1]], neurons = neuronList[c[2]], batch = batchList[c[3]];
    double acc = 95;
    acc -= 6 * pow(log10(lr) + 2.5, 2);
    acc -= 2 * pow(layers - 2.5, 2);
    acc -= 1.5 * pow(log2Of(neurons) - 6.5, 2);
    acc -= 1.0 * pow(log2Of(batch) - 5, 2);
    return acc;
}

void show(int c[]) {
    cout << "lr=" << lrList[c[0]] << ", layers=" << layerList[c[1]] << ", neurons="
         << neuronList[c[2]] << ", batch=" << batchList[c[3]]
         << " -> validation accuracy " << validationAccuracy(c) << "%\n";
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (validationAccuracy(pop[a]) > validationAccuracy(pop[b])) return a;
    return b;
}

int main() {
    srand(time(0));
    for (int k = 0; k < POP; k++)
        for (int i = 0; i < G; i++) pop[k][i] = rand() % geneSize[i];
    for (int i = 0; i < G; i++) best[i] = pop[0][i];

    for (int g = 1; g <= GEN; g++) {
        double avg = 0;
        for (int k = 0; k < POP; k++) {
            if (validationAccuracy(pop[k]) > validationAccuracy(best))
                for (int i = 0; i < G; i++) best[i] = pop[k][i];
            avg += validationAccuracy(pop[k]) / POP;
        }
        if (g % 5 == 0 || g == 1)
            cout << "Generation " << g << " : best = " << validationAccuracy(best) << "%, average = " << avg << "%\n";

        for (int i = 0; i < G; i++) newPop[0][i] = best[i];
        for (int k = 1; k < POP; k++) {
            int p1 = tournament(), p2 = tournament();
            for (int i = 0; i < G; i++) {
                if (rand() % 2) newPop[k][i] = pop[p1][i];
                else newPop[k][i] = pop[p2][i];
                if (rand() % 100 < 15) newPop[k][i] = rand() % geneSize[i];
            }
        }
        for (int k = 0; k < POP; k++)
            for (int i = 0; i < G; i++) pop[k][i] = newPop[k][i];
    }

    cout << "\nBest hyperparameters : ";
    show(best);
    return 0;
}

// ============================ EXPLANATION ============================
// A chromosome has 4 genes, each an index into a list of allowed values:
// learning rate, number of hidden layers, neurons per layer and batch size.
// In a real experiment, the fitness would be obtained by training the network
// with these values and measuring validation accuracy. Training a network in a
// lab program takes too long, so validationAccuracy() is a simple formula that
// imitates typical behaviour: accuracy is highest near lr = 0.003, 2-3 layers,
// about 90 neurons and batch 32, and falls as values move away. The GA uses
// elitism, tournament selection, uniform crossover and random-reset mutation.
// The best and average accuracy of each generation are printed so different
// generations can be compared, and the best combination is shown at the end.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are hyperparameters?
//     Settings chosen before training, e.g. learning rate, layers, neurons, batch size.
// Q2. How are hyperparameters different from parameters?
//     Parameters (weights) are learned during training; hyperparameters are not.
// Q3. How is a chromosome encoded here?
//     4 integer genes, each an index into a list of allowed values.
// Q4. What is the fitness function?
//     Validation accuracy of the network with those hyperparameters.
// Q5. Why validation accuracy and not training accuracy?
//     Training accuracy can be high due to overfitting; validation shows generalisation.
// Q6. Why is a formula used instead of real training?
//     Real training is slow; the formula simulates validation accuracy for the lab.
// Q7. What happens if the learning rate is too high?
//     Training diverges or oscillates.
// Q8. What happens if it is too low?
//     Training is very slow and may get stuck.
// Q9. What is the effect of batch size?
//     Small batches give noisy but frequent updates; large batches are smooth but need more memory.
// Q10. What are other hyperparameter tuning methods?
//     Grid search, random search, Bayesian optimisation.
// Q11. Advantage of GA over grid search?
//     It explores large spaces without trying every combination.
// Q12. What is uniform crossover?
//     Each gene is taken from either parent with equal probability.
// Q13. Why print average fitness per generation?
//     To see the whole population improving, not only the best.
// Q14. What is the search space size?
//     5 x 4 x 5 x 4 = 400 combinations.
// Q15. What is overfitting?
//     Model fits training data very well but performs poorly on unseen data.
// Q16. How would cross-validation improve the fitness?
//     Averaging accuracy over k folds gives a more reliable estimate.
