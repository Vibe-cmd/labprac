#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int NV = 10, NC = 30, POP = 60, GEN = 300;
double cx[NC], cy[NC], need[NC];
double battery[NV], rate[NV];
int pop[POP][NC], newPop[POP][NC], best[NC];

double dist(double x1, double y1, double x2, double y2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

double vehicleEnergy(int c[], int v) {
    double e = 0, x = 50, y = 50;
    for (int i = 0; i < NC; i++)
        if (c[i] == v) {
            e += rate[v] * dist(cx[i], cy[i], x, y) + need[i];
            x = cx[i]; y = cy[i];
        }
    if (x != 50 || y != 50) e += rate[v] * dist(x, y, 50, 50);
    return e;
}

double fitness(int c[]) {
    double total = 0;
    for (int v = 0; v < NV; v++) {
        double e = vehicleEnergy(c, v);
        total += e;
        if (e > battery[v]) total += 1000 + 10 * (e - battery[v]);
    }
    return total;
}

int tournament() {
    int a = rand() % POP, b = rand() % POP;
    if (fitness(pop[a]) < fitness(pop[b])) return a;
    return b;
}

int main() {
    srand(7);
    for (int i = 0; i < NC; i++) {
        cx[i] = rand() % 101;
        cy[i] = rand() % 101;
        need[i] = 2 + rand() % 5;
    }
    for (int v = 0; v < NV; v++) {
        battery[v] = 120 + rand() % 60;
        rate[v] = 0.3 + (rand() % 30) / 100.0;
    }
    srand(time(0));

    for (int i = 0; i < POP; i++)
        for (int k = 0; k < NC; k++) pop[i][k] = rand() % NV;
    for (int k = 0; k < NC; k++) best[k] = pop[0][k];

    for (int g = 1; g <= GEN; g++) {
        for (int i = 0; i < POP; i++)
            if (fitness(pop[i]) < fitness(best))
                for (int k = 0; k < NC; k++) best[k] = pop[i][k];

        for (int k = 0; k < NC; k++) newPop[0][k] = best[k];
        for (int i = 1; i < POP; i++) {
            int p1 = tournament(), p2 = tournament();
            for (int k = 0; k < NC; k++) {
                if (rand() % 2) newPop[i][k] = pop[p1][k];
                else newPop[i][k] = pop[p2][k];
                if (rand() % 100 < 3) newPop[i][k] = rand() % NV;
            }
        }
        for (int i = 0; i < POP; i++)
            for (int k = 0; k < NC; k++) pop[i][k] = newPop[i][k];

        if (g % 50 == 0) cout << "Generation " << g << " : total energy = " << fitness(best) << "\n";
    }

    cout << "\nOptimised Delivery Routes :\n";
    double total = 0;
    for (int v = 0; v < NV; v++) {
        double e = vehicleEnergy(best, v);
        total += e;
        cout << "  EV" << v + 1 << " : Depot -> ";
        for (int i = 0; i < NC; i++)
            if (best[i] == v) cout << "C" << i + 1 << " -> ";
        cout << "Depot | energy " << (int)e << " / battery " << (int)battery[v] << "\n";
    }
    cout << "Total Energy Consumption : " << total << " kWh\n";
    return 0;
}

// ============================ EXPLANATION ============================
// Data: 30 customers with (x, y) location and an energy need for delivery, and
// 10 electric vehicles, each with a battery capacity and an energy rate per km
// (generated with a fixed seed so the data is the same every run). A
// chromosome has 30 genes: gene i is the vehicle that serves customer i, so
// every customer is always assigned. Each vehicle leaves the depot at (50, 50),
// visits its customers in index order and returns. Its energy = rate x distance
// + delivery needs. Fitness = total energy of the fleet plus a large penalty if
// any vehicle exceeds its battery capacity (minimise). The GA uses elitism,
// tournament selection, uniform crossover and random-reset mutation (3%).
// The optimised routes, energy per EV and total consumption are printed.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How are vehicle routes represented as a chromosome?
//     Gene i = vehicle number assigned to customer i.
// Q2. How is it ensured that all customers are served?
//     Every gene must hold some vehicle, so every customer has one.
// Q3. What is the fitness function?
//     Total energy consumption + penalty for exceeding battery capacity.
// Q4. Why is a penalty used for the battery constraint?
//     It keeps infeasible solutions in the population but makes them unattractive.
// Q5. What is uniform crossover?
//     Each gene of the child is copied from either parent with 50% probability.
// Q6. Why is the mutation rate small (3%)?
//     Too many random changes would destroy good assignments.
// Q7. What does srand(7) do before data generation?
//     Generates the same customer data every run, so results are comparable.
// Q8. What is the classical name of this problem?
//     Capacitated / Electric Vehicle Routing Problem (EVRP).
// Q9. Is visiting order optimised here?
//     No, only the assignment; a second permutation part could optimise order.
// Q10. How is the energy of one vehicle computed?
//     rate x total distance travelled + sum of delivery energy needs.
// Q11. What does the dist() function compute?
//     sqrt(dx*dx + dy*dy), the Euclidean distance between two points.
// Q12. Why is VRP hard?
//     It combines assignment and TSP; it is NP-hard.
// Q13. What is the role of elitism?
//     It preserves the best fleet plan found so far.
// Q14. How would you make use of fewer vehicles?
//     Add a fixed cost per used vehicle into the fitness.
// Q15. What is exploration vs exploitation in GA?
//     Exploration searches new areas (mutation); exploitation refines good areas (selection, crossover).
// Q16. How do you know the result is feasible?
//     Each EV's energy is shown against its battery capacity.
