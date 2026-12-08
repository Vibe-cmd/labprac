#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NF = 20, NSAMP = 60, POP = 30, GEN = 40;
double X[NSAMP][NF];
int Y[NSAMP];
int pop[POP][NF], newPop[POP][NF], best[NF];
double fit[POP];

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

int countOnes(int m[]) {
    int c = 0;
    for (int f = 0; f < NF; f++) c += m[f];
    return c;
}

double fitness(int m[]) {
    if (countOnes(m) == 0) return 0;
    return accuracy(m) - 0.5 * countOnes(m);
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (fit[a] > fit[b]) return a;
    return b;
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

    for (int i = 0; i < POP; i++)
        for (int f = 0; f < NF; f++) pop[i][f] = rand() % 2;
    for (int f = 0; f < NF; f++) best[f] = pop[0][f];
    double bestFit = fitness(best);

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++) {
            fit[i] = fitness(pop[i]);
            if (fit[i] > bestFit) {
                bestFit = fit[i];
                for (int f = 0; f < NF; f++) best[f] = pop[i][f];
            }
        }
        for (int f = 0; f < NF; f++) newPop[0][f] = best[f];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            int cut = rand() % NF;
            for (int f = 0; f < NF; f++) {
                if (f < cut) newPop[i][f] = pop[p1][f];
                else newPop[i][f] = pop[p2][f];
                if (rand() % 100 < 5) newPop[i][f] = 1 - newPop[i][f];
            }
        }
        for (int i = 0; i < POP; i++)
            for (int f = 0; f < NF; f++) pop[i][f] = newPop[i][f];

        if (g % 10 == 0) cout << "Generation " << g << " : best fitness = " << bestFit << "\n";
    }

    int all[NF];
    for (int f = 0; f < NF; f++) all[f] = 1;
    cout << "\nAll 20 features      : accuracy = " << accuracy(all) << "%\n";
    cout << "Selected " << countOnes(best) << " features : accuracy = " << accuracy(best) << "%\n";
    cout << "Chromosome : ";
    for (int f = 0; f < NF; f++) cout << best[f];
    cout << "\nSelected features : ";
    for (int f = 0; f < NF; f++)
        if (best[f]) cout << "F" << f << " ";
    cout << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// A synthetic dataset of 60 samples and 20 features is created (fixed seed):
// features F0-F3 depend on the class (useful), F4 is an almost exact copy of F0
// (redundant) and F5-F19 are random noise (irrelevant). A chromosome is a
// binary string of length 20; bit f = 1 means feature f is selected. The
// classifier is 1-Nearest Neighbour (k-NN with k = 1) evaluated with
// leave-one-out cross-validation on the selected features only. Fitness =
// accuracy - 0.5 x (number of selected features), so the GA prefers high
// accuracy with few features. The GA uses elitism, tournament selection,
// single-point crossover and bit-flip mutation. Finally the accuracy with all
// 20 features is compared with the accuracy using the selected subset.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is feature selection?
//     Choosing a subset of relevant features to build a model.
// Q2. Why remove irrelevant or redundant features?
//     They add noise, increase computation and can reduce accuracy (curse of dimensionality).
// Q3. How is a chromosome represented?
//     A 20-bit binary string; 1 = feature selected, 0 = not selected.
// Q4. What is the fitness function?
//     Classification accuracy minus a penalty per selected feature.
// Q5. Which classifier is used to evaluate a subset?
//     1-Nearest Neighbour (k-NN) using Euclidean distance.
// Q6. What is leave-one-out cross-validation?
//     Each sample is tested using all the other samples as training data.
// Q7. What is bit-flip mutation?
//     Changing a 0 to 1 or 1 to 0 with small probability.
// Q8. Is this a wrapper or filter method?
//     Wrapper: it uses the classifier's accuracy to judge subsets.
// Q9. Name some filter methods.
//     Correlation, chi-square, information gain, mutual information.
// Q10. What is the search space size?
//     2^20 = 1,048,576 subsets.
// Q11. Why is the all-zero chromosome given fitness 0?
//     A classifier cannot work with no features.
// Q12. Why does k-NN suffer from irrelevant features?
//     Distances are affected equally by noisy features, hiding the useful ones.
// Q13. What is overfitting in feature selection?
//     Selecting features that fit the validation data by chance and not new data.
// Q14. How is redundancy shown in this data?
//     F4 is almost a copy of F0, so selecting both adds little.
// Q15. How could PCA differ from this approach?
//     PCA creates new combined features; selection keeps original features.
// Q16. What is the trade-off weight 0.5 for?
//     It balances accuracy against the number of features selected.
