#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

const int N = 8, POP = 40, GEN = 150;
int skill[N] = {7, 3, 9, 5, 6, 2, 8, 4};
int req[N] = {5, 9, 2, 7, 4, 8, 3, 6};

int compat(int e, int t) {
    return 10 - abs(skill[e] - req[t]);
}

int fitness(vector<int> &c) {
    int s = 0;
    for (int e = 0; e < N; e++) s += compat(e, c[e]);
    return s;
}

vector<int> tournament(vector<vector<int>> &pop) {
    vector<int> &a = pop[rand() % POP], &b = pop[rand() % POP];
    return fitness(a) > fitness(b) ? a : b;
}

vector<int> orderCrossover(vector<int> &p1, vector<int> &p2) {
    int l = rand() % N, r = rand() % N;
    if (l > r) swap(l, r);
    vector<int> child(N, -1);
    for (int i = l; i <= r; i++) child[i] = p1[i];
    int pos = (r + 1) % N;
    for (int k = 0; k < N; k++) {
        int gene = p2[(r + 1 + k) % N];
        if (find(child.begin(), child.end(), gene) == child.end()) {
            child[pos] = gene;
            pos = (pos + 1) % N;
        }
    }
    return child;
}

int main() {
    srand(time(0));
    vector<vector<int>> pop(POP, vector<int>(N));
    for (auto &c : pop) {
        for (int i = 0; i < N; i++) c[i] = i;
        for (int k = N - 1; k > 0; k--) swap(c[k], c[rand() % (k + 1)]);
    }

    vector<int> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &c : pop)
            if (fitness(c) > fitness(best)) best = c;

        vector<vector<int>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<int> p1 = tournament(pop), p2 = tournament(pop);
            vector<int> child = orderCrossover(p1, p2);
            if (rand() % 100 < 20) swap(child[rand() % N], child[rand() % N]);
            next.push_back(child);
        }
        pop = next;
        if (g % 25 == 0) cout << "Generation " << g << " : best productivity = " << fitness(best) << "\n";
    }

    cout << "\nOptimal Assignment :\n";
    for (int e = 0; e < N; e++)
        cout << "  Employee E" << e + 1 << " (skill " << skill[e] << ") -> Task T" << best[e] + 1
             << " (needs " << req[best[e]] << ")  score " << compat(e, best[e]) << "\n";
    cout << "Total Productivity : " << fitness(best) << " / " << 10 * N << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Each employee has a skill level and each task has a required skill level.
// Compatibility (productivity) of employee e on task t is 10 - |skill - req|,
// so a perfect match scores 10. A chromosome is a permutation: gene e is the
// task given to employee e. Because it is a permutation, every task is
// assigned to exactly one employee automatically. Fitness is the sum of
// compatibilities (maximise). The GA uses elitism, tournament selection,
// Order Crossover (which keeps the permutation valid) and swap mutation.
// Progress is printed every 25 generations and the final assignment with each
// employee's score and the total productivity is displayed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is the chromosome represented?
//     As a permutation where index = employee and value = task.
// Q2. How do we ensure every task is assigned exactly once?
//     Permutation encoding plus permutation-preserving operators (OX, swap).
// Q3. What is the fitness function?
//     Sum of compatibility scores 10 - |skill - requirement|.
// Q4. Is this maximisation or minimisation?
//     Maximisation of total productivity.
// Q5. What is the classical name of this problem?
//     The Assignment Problem, exactly solvable by the Hungarian algorithm.
// Q6. Why use a GA if Hungarian exists?
//     To demonstrate GA; GA also works with complex non-linear fitness functions.
// Q7. What is selection pressure?
//     How strongly fitter individuals are preferred during selection.
// Q8. How does tournament size affect pressure?
//     Larger tournaments increase selection pressure.
// Q9. What does crossover do?
//     Combines parts of two parents to create offspring (exploitation).
// Q10. What does mutation do?
//     Introduces small random changes (exploration).
// Q11. What is premature convergence?
//     The population becomes similar too early and gets stuck in a local optimum.
// Q12. What is the maximum possible fitness here?
//     80 (8 employees x 10).
// Q13. What is elitism and why use it?
//     Keeping the best solution each generation so fitness never decreases.
// Q14. What is the search space size?
//     8! = 40320 assignments.
// Q15. What other selection methods exist?
//     Roulette wheel, rank selection, stochastic universal sampling.
// Q16. How would you handle an employee who cannot do a task?
//     Give that pair a very low (penalty) compatibility.
