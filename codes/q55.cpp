#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NF = 20, NSAMP = 60, ANTS = 15, ITER = 25;
const double ALPHA = 1, BETA = 1, RHO = 0.2;
double X[NSAMP][NF];
int Y[NSAMP];
double tau[NF], eta[NF];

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

int main() {
    srand(5);
    for (int i = 0; i < NSAMP; i++) {
        Y[i] = i % 2;
        for (int f = 0; f < NF; f++) X[i][f] = rnd() * 3;
        for (int f = 0; f < 4; f++) X[i][f] = Y[i] * 0.8 + rnd() * 1.5;
        X[i][4] = X[i][0] + rnd() * 0.1;
    }
    srand(time(0));

    for (int f = 0; f < NF; f++) {
        double m0 = 0, m1 = 0;
        for (int i = 0; i < NSAMP; i++) (Y[i] ? m1 : m0) += X[i][f] / (NSAMP / 2);
        eta[f] = fabs(m1 - m0) + 0.01;
        tau[f] = 1.0;
    }

    int best[NF] = {0};
    double bestFit = -1;

    for (int it = 1; it <= ITER; it++) {
        int subset[ANTS][NF];
        double fit[ANTS];
        for (int k = 0; k < ANTS; k++) {
            for (int f = 0; f < NF; f++) subset[k][f] = 0;
            int size = 2 + rand() % 7;
            for (int s = 0; s < size; s++) {
                double prob[NF], sum = 0;
                for (int f = 0; f < NF; f++) {
                    prob[f] = subset[k][f] ? 0 : pow(tau[f], ALPHA) * pow(eta[f], BETA);
                    sum += prob[f];
                }
                double r = rnd() * sum, acc = 0;
                int pick = -1;
                for (int f = 0; f < NF; f++) {
                    if (subset[k][f]) continue;
                    pick = f;
                    acc += prob[f];
                    if (acc >= r) break;
                }
                subset[k][pick] = 1;
            }
            fit[k] = accuracy(subset[k]) - 0.5 * size;
            if (fit[k] > bestFit) {
                bestFit = fit[k];
                for (int f = 0; f < NF; f++) best[f] = subset[k][f];
            }
        }

        for (int f = 0; f < NF; f++) tau[f] *= (1 - RHO);
        for (int k = 0; k < ANTS; k++)
            for (int f = 0; f < NF; f++)
                if (subset[k][f]) tau[f] += fit[k] / 100.0;

        if (it % 5 == 0) cout << "Iteration " << it << " : best fitness = " << bestFit << "\n";
    }

    int all[NF], cnt = 0;
    for (int f = 0; f < NF; f++) { all[f] = 1; cnt += best[f]; }
    cout << "\nAll 20 features : accuracy = " << accuracy(all) << "%\n";
    cout << "Selected " << cnt << " features : accuracy = " << accuracy(best) << "%\n";
    cout << "Selected : ";
    for (int f = 0; f < NF; f++)
        if (best[f]) cout << "F" << f << " ";
    cout << "\n\nFinal pheromone per feature :\n";
    for (int f = 0; f < NF; f++) cout << "  F" << f << " : " << tau[f] << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// The same style of synthetic dataset is used: 60 samples, 20 features, where
// F0-F3 are informative, F4 is redundant (copy of F0) and the rest are noise.
// Every feature is a node with a pheromone value tau[f] (starting at 1) and a
// heuristic eta[f] = |mean of class 1 - mean of class 0|, so features that
// separate the classes look attractive. Each ant chooses a random subset size
// (2 to 8) and then picks features one by one using roulette-wheel selection
// with probability tau^ALPHA x eta^BETA among features not yet chosen. A subset
// is evaluated with leave-one-out 1-NN accuracy; fitness = accuracy - 0.5 x size.
// Pheromone evaporates and each ant adds fitness/100 to the features it chose,
// so features that appear in good subsets gain pheromone. The best subset is
// compared with using all features, and the final pheromone values are shown.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is feature selection mapped to ACO?
//     Features are nodes; an ant's path (set of visited nodes) is a feature subset.
// Q2. Where is pheromone stored?
//     On each feature node (tau[f]).
// Q3. What heuristic information is used?
//     Difference between class means for that feature (a simple filter score).
// Q4. How does an ant build a subset?
//     It picks features one at a time by roulette wheel until its subset size is reached.
// Q5. What is the fitness of a subset?
//     1-NN leave-one-out accuracy minus 0.5 per selected feature.
// Q6. How is pheromone updated based on quality?
//     Each chosen feature receives pheromone proportional to the ant's fitness.
// Q7. What do the final pheromone values show?
//     Which features the colony found most useful (high tau).
// Q8. Why is the heuristic helpful?
//     It guides ants toward relevant features early in the search.
// Q9. Why choose a random subset size?
//     So ants explore subsets of different sizes.
// Q10. What is the advantage of combining filter and wrapper ideas?
//     Filter heuristic guides search; wrapper fitness gives accurate evaluation.
// Q11. Why does accuracy improve with fewer features?
//     Irrelevant noisy features hurt distance-based classifiers like k-NN.
// Q12. What is evaporation's role here?
//     Reduces pheromone of features that are rarely in good subsets.
// Q13. What does rho = 0.2 mean?
//     20% of pheromone evaporates each iteration.
// Q14. Compare ACO and GA feature selection.
//     ACO constructs subsets using learned feature desirability; GA evolves bit strings.
// Q15. What is the dataset used?
//     A synthetic 60 x 20 dataset with known useful, redundant and noise features.
// Q16. What is k-NN?
//     A classifier that predicts the class of the nearest training sample(s).
