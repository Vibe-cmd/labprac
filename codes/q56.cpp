#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int H = 16, W = 32, L = 64, ANTS = 15, ITER = 40;
const double RHO = 0.2;
int img[H][W];
double hist[256], tau1[L], tau2[L];

double rnd() { return rand() / (double)RAND_MAX; }

double otsu(int t1, int t2) {
    if (t1 >= t2) return 0;
    double total = 0, mean = 0;
    for (int i = 0; i < 256; i++) { total += hist[i]; mean += i * hist[i]; }
    mean /= total;
    int lo[3] = {0, t1 + 1, t2 + 1}, hi[3] = {t1, t2, 255};
    double var = 0;
    for (int k = 0; k < 3; k++) {
        double wk = 0, mk = 0;
        for (int i = lo[k]; i <= hi[k]; i++) { wk += hist[i]; mk += i * hist[i]; }
        if (wk == 0) continue;
        mk /= wk;
        var += (wk / total) * (mk - mean) * (mk - mean);
    }
    return var;
}

int roulette(double tau[], int from) {
    double sum = 0;
    for (int i = from; i < L; i++) sum += tau[i];
    double r = rnd() * sum, acc = 0;
    for (int i = from; i < L; i++) {
        acc += tau[i];
        if (acc >= r) return i;
    }
    return L - 1;
}

int main() {
    srand(11);
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) {
            int base = 50;
            if ((i - 8) * (i - 8) + (j - 16) * (j - 16) / 4 < 40) base = 130;
            if ((i - 8) * (i - 8) + (j - 16) * (j - 16) / 4 < 10) base = 210;
            img[i][j] = base + rand() % 31 - 15;
            hist[img[i][j]]++;
        }
    srand(time(0));
    for (int i = 0; i < L; i++) tau1[i] = tau2[i] = 1.0;

    int bestT1 = 0, bestT2 = 0;
    double bestF = -1;
    for (int it = 1; it <= ITER; it++) {
        int a1[ANTS], a2[ANTS];
        double f[ANTS];
        for (int k = 0; k < ANTS; k++) {
            a1[k] = roulette(tau1, 0);
            a2[k] = a1[k] + 1 < L ? roulette(tau2, a1[k] + 1) : L - 1;
            f[k] = otsu(a1[k] * 4, a2[k] * 4);
            if (f[k] > bestF) { bestF = f[k]; bestT1 = a1[k] * 4; bestT2 = a2[k] * 4; }
        }
        for (int i = 0; i < L; i++) { tau1[i] *= (1 - RHO); tau2[i] *= (1 - RHO); }
        for (int k = 0; k < ANTS; k++) {
            tau1[a1[k]] += f[k] / bestF;
            tau2[a2[k]] += f[k] / bestF;
        }
        if (it % 10 == 0) cout << "Iteration " << it << " : T1 = " << bestT1 << ", T2 = " << bestT2 << ", variance = " << bestF << "\n";
    }

    cout << "\nOptimised thresholds : T1 = " << bestT1 << ", T2 = " << bestT2 << "\n";
    string shade = " .:-=+*#%@";
    cout << "\nOriginal image                       Segmented image\n";
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) cout << shade[img[i][j] * 10 / 256];
        cout << "     ";
        for (int j = 0; j < W; j++) cout << (img[i][j] <= bestT1 ? '.' : img[i][j] <= bestT2 ? 'o' : '@');
        cout << "\n";
    }

    int c[3] = {0, 0, 0};
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) c[img[i][j] <= bestT1 ? 0 : img[i][j] <= bestT2 ? 1 : 2]++;
    cout << "\nPixels per region : background = " << c[0] << ", tissue = " << c[1] << ", core = " << c[2] << "\n";
    return 0;
}

// ============================ EXPLANATION ============================
// A synthetic 16 x 32 grayscale image (background, tissue and bright core with
// noise) is created and its histogram computed. A solution is a pair of
// thresholds (T1 < T2) that splits pixels into three regions. Intensities are
// grouped into 64 levels of width 4, and two pheromone arrays store how good
// each level has been as the first threshold (tau1) and as the second (tau2).
// Each ant picks T1 by roulette wheel over tau1, then T2 from levels above T1
// over tau2. Segmentation quality is Otsu's between-class variance (higher =
// better separated regions). Pheromone evaporates, and each ant adds
// (its quality / best quality) to the levels it chose, so good thresholds
// attract more ants. The original and segmented images are shown side by side,
// with the pixel count of each region for comparison.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is a solution in this ACO?
//     A pair of thresholds (T1, T2) for three-level segmentation.
// Q2. How do ants construct a threshold combination?
//     Choose T1 using tau1, then T2 > T1 using tau2, both by roulette wheel.
// Q3. Why group intensities into 64 levels?
//     Fewer choices make learning faster; each level covers 4 intensities.
// Q4. What is the segmentation quality measure?
//     Otsu's between-class variance.
// Q5. How is pheromone updated?
//     Evaporate by rho, then add quality / best quality to the chosen levels.
// Q6. Why normalise by best quality?
//     Keeps deposit values in a stable range (0 to 1).
// Q7. What is thresholding-based segmentation?
//     Labeling pixels by comparing their intensity with threshold values.
// Q8. Why is noise added to the image?
//     To mimic real scans where pixel values vary.
// Q9. How are original and segmented images compared?
//     Printed side by side, plus pixel counts per region.
// Q10. Is there a heuristic term here?
//     No, ants use only pheromone; a histogram-valley heuristic could be added.
// Q11. What is the difference between this and the PSO version?
//     PSO moves continuous threshold values; ACO samples discrete levels using pheromone.
// Q12. What does a high value in tau1[i] mean?
//     Level i has often been a good first threshold.
// Q13. Why must T1 be less than T2?
//     Otherwise the three intensity classes are not well defined.
// Q14. What are applications of segmentation in medicine?
//     Detecting tumours, measuring organs, separating tissue types.
// Q15. What is Otsu's single-threshold method?
//     Exhaustively tries all thresholds and picks the one with maximum between-class variance.
// Q16. How would you segment into 4 regions?
//     Add a third threshold and a third pheromone array.
