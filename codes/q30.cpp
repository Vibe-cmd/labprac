#include <iostream>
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
double pop[POP][NG], newPop[POP][NG], best[NG];

double rnd() { return rand() / (double)RAND_MAX; }

void repair(double p[]) {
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

double cost(double p[]) {
    double total = 0, sum = 0;
    for (int i = 0; i < NG; i++) {
        total += a[i] + b[i] * p[i] + c[i] * p[i] * p[i];
        sum += p[i];
    }
    double gap = sum - DEMAND;
    if (gap < 0) gap = -gap;
    return total + 1000 * gap;
}

int tournament() {
    int x = rand() % POP, y = rand() % POP;
    if (cost(pop[x]) < cost(pop[y])) return x;
    return y;
}

int main() {
    srand(time(0));
    for (int k = 0; k < POP; k++) {
        for (int i = 0; i < NG; i++) pop[k][i] = pmin[i] + rnd() * (pmax[i] - pmin[i]);
        repair(pop[k]);
    }
    for (int i = 0; i < NG; i++) best[i] = pop[0][i];

    for (int g = 1; g <= GEN; g++) {
        for (int k = 0; k < POP; k++)
            if (cost(pop[k]) < cost(best))
                for (int i = 0; i < NG; i++) best[i] = pop[k][i];

        for (int i = 0; i < NG; i++) newPop[0][i] = best[i];
        for (int k = 1; k < POP; k++) {
            int p1 = tournament(), p2 = tournament();
            double alpha = rnd();
            for (int i = 0; i < NG; i++) {
                newPop[k][i] = alpha * pop[p1][i] + (1 - alpha) * pop[p2][i];
                if (rnd() < 0.1) newPop[k][i] += (rnd() - 0.5) * 20;
            }
            repair(newPop[k]);
        }
        for (int k = 0; k < POP; k++)
            for (int i = 0; i < NG; i++) pop[k][i] = newPop[k][i];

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
