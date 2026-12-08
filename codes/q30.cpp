#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NG = 5, POP = 40, GEN = 200;
const double DEMAND = 500;
double pmin[NG] = {50, 40, 30, 60, 20};
double pmax[NG] = {150, 120, 100, 180, 90};
double a[NG] = {100, 120, 80, 150, 60};
double b[NG] = {2.0, 1.8, 2.2, 1.6, 2.4};
double c[NG] = {0.010, 0.012, 0.008, 0.015, 0.009};

double rnd() { return rand() / (double)RAND_MAX; }

void repair(vector<double> &p) {
    for (int it = 0; it < 20; it++) {
        double sum = 0;
        for (int i = 0; i < NG; i++) {
            if (p[i] < pmin[i]) p[i] = pmin[i];
            if (p[i] > pmax[i]) p[i] = pmax[i];
            sum += p[i];
        }
        double diff = DEMAND - sum;
        if (diff > -0.01 && diff < 0.01) return;
        for (int i = 0; i < NG; i++) p[i] += diff / NG;
    }
}

double cost(vector<double> &p) {
    double total = 0, sum = 0;
    for (int i = 0; i < NG; i++) {
        total += a[i] + b[i] * p[i] + c[i] * p[i] * p[i];
        sum += p[i];
    }
    double gap = sum - DEMAND;
    return total + 1000 * (gap > 0 ? gap : -gap);
}

vector<double> tournament(vector<vector<double>> &pop) {
    vector<double> &x = pop[rand() % POP], &y = pop[rand() % POP];
    return cost(x) < cost(y) ? x : y;
}

int main() {
    srand(time(0));
    vector<vector<double>> pop(POP, vector<double>(NG));
    for (auto &p : pop) {
        for (int i = 0; i < NG; i++) p[i] = pmin[i] + rnd() * (pmax[i] - pmin[i]);
        repair(p);
    }

    vector<double> best = pop[0];
    for (int g = 1; g <= GEN; g++) {
        for (auto &p : pop)
            if (cost(p) < cost(best)) best = p;
        vector<vector<double>> next;
        next.push_back(best);
        while ((int)next.size() < POP) {
            vector<double> p1 = tournament(pop), p2 = tournament(pop);
            vector<double> child(NG);
            double alpha = rnd();
            for (int i = 0; i < NG; i++) {
                child[i] = alpha * p1[i] + (1 - alpha) * p2[i];
                if (rnd() < 0.1) child[i] += (rnd() - 0.5) * 20;
            }
            repair(child);
            next.push_back(child);
        }
        pop = next;
        if (g % 40 == 0) cout << "Generation " << g << " : cost = " << cost(best) << "\n";
    }

    cout << "\nOptimal Generation Schedule (Demand = " << DEMAND << " MW)\n";
    double total = 0;
    for (int i = 0; i < NG; i++) {
        cout << "  G" << i + 1 << " : " << best[i] << " MW  (limits " << pmin[i] << "-" << pmax[i] << ")\n";
        total += best[i];
    }
    cout << "Total Generation : " << total << " MW\n";
    cout << "Total Cost : Rs " << cost(best) << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Economic Load Dispatch: five generators must together supply DEMAND = 500 MW
// at minimum cost. Each generator's cost is quadratic: a + b*P + c*P^2, and its
// output must stay within [Pmin, Pmax]. A chromosome is a vector of five real
// numbers (MW output of each generator). repair() first clamps each gene to its
// limits and then spreads the remaining difference (demand - total) equally,
// repeating until the total equals the demand; a penalty in cost() covers any
// tiny remaining mismatch. The GA uses elitism, tournament selection, arithmetic
// (blend) crossover and a small random mutation, then prints each generator's
// output, the total generation and the minimum total cost.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is Economic Load Dispatch?
//     Deciding outputs of generators to meet demand at minimum total cost.
// Q2. What is the cost function of a generator?
//     F(P) = a + b*P + c*P^2 (quadratic).
// Q3. What are the constraints?
//     Total output = demand (equality), Pmin <= P <= Pmax (bounds).
// Q4. How is a chromosome represented?
//     A real-valued vector of generator outputs.
// Q5. How is the demand constraint satisfied?
//     A repair function adjusts outputs until their sum equals demand.
// Q6. What is a repair method?
//     Converting an infeasible solution into a feasible one.
// Q7. What is arithmetic crossover?
//     child = alpha*p1 + (1 - alpha)*p2 for real-valued genes.
// Q8. Why is real coding used instead of binary?
//     Outputs are continuous values; real coding is more precise and simple.
// Q9. What is the classical solution method?
//     Lambda iteration (equal incremental cost) when there are no complex constraints.
// Q10. What is incremental cost?
//     dF/dP = b + 2cP; at optimum all generators have equal incremental cost.
// Q11. Why use GA for ELD?
//     It handles non-convex costs, valve-point effects and prohibited zones easily.
// Q12. What is the role of the penalty term?
//     Discourages any leftover mismatch between generation and demand.
// Q13. Why are cheaper generators loaded more?
//     They have lower incremental cost, reducing total cost.
// Q14. What happens if demand exceeds total Pmax?
//     No feasible solution exists.
// Q15. What is mutation's role in real-coded GA?
//     It slightly perturbs outputs to explore nearby solutions.
// Q16. Name an extension of ELD.
//     Including transmission losses (B-coefficients) or emission costs.
