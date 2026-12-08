#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int H = 16, W = 32, P = 20, ITER = 50, D = 2;
int img[H][W];
double hist[256];
double w = 0.7, c1 = 1.5, c2 = 1.5;

double rnd() { return rand() / (double)RAND_MAX; }

double otsu(double t[]) {
    int t1 = (int)t[0], t2 = (int)t[1];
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

    double x[P][D], v[P][D], pbest[P][D], pbestF[P], gbest[D], gbestF = -1;
    for (int i = 0; i < P; i++) {
        for (int d = 0; d < D; d++) { x[i][d] = rnd() * 255; v[i][d] = 0; pbest[i][d] = x[i][d]; }
        pbestF[i] = otsu(x[i]);
        if (pbestF[i] > gbestF) { gbestF = pbestF[i]; gbest[0] = x[i][0]; gbest[1] = x[i][1]; }
    }

    for (int t = 1; t <= ITER; t++) {
        for (int i = 0; i < P; i++) {
            for (int d = 0; d < D; d++) {
                v[i][d] = w * v[i][d] + c1 * rnd() * (pbest[i][d] - x[i][d]) + c2 * rnd() * (gbest[d] - x[i][d]);
                x[i][d] += v[i][d];
                if (x[i][d] < 0) x[i][d] = 0;
                if (x[i][d] > 255) x[i][d] = 255;
            }
            double f = otsu(x[i]);
            if (f > pbestF[i]) { pbestF[i] = f; pbest[i][0] = x[i][0]; pbest[i][1] = x[i][1]; }
            if (f > gbestF) { gbestF = f; gbest[0] = x[i][0]; gbest[1] = x[i][1]; }
        }
        if (t % 10 == 0) cout << "Iteration " << t << " : between-class variance = " << gbestF << "\n";
    }

    int t1 = (int)gbest[0], t2 = (int)gbest[1];
    cout << "\nOptimal thresholds : T1 = " << t1 << ", T2 = " << t2 << "\n";

    string shade = " .:-=+*#%@";
    cout << "\nOriginal image (intensity shades)          Segmented image (3 regions)\n";
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) cout << shade[img[i][j] * 10 / 256];
        cout << "   ";
        for (int j = 0; j < W; j++) cout << (img[i][j] <= t1 ? '.' : img[i][j] <= t2 ? 'o' : '@');
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// A synthetic 16 x 32 grayscale "medical image" is created (fixed seed): dark
// background (~50), a tissue region (~130) and a bright core (~210), each with
// random noise. Its histogram is computed. A particle holds two thresholds T1
// and T2 that divide the intensities into three classes. The fitness is Otsu's
// between-class variance: sum over classes of (class probability) x (class mean
// - global mean)^2; a larger value means better separated regions, so it is
// maximised (T1 must be less than T2). PSO updates the two thresholds with the
// velocity equation, clamps them to [0, 255] and tracks pBest and gBest. The
// original image is printed with intensity shades and the segmented image with
// '.', 'o' and '@' for the three regions so they can be compared.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is image segmentation?
//     Dividing an image into regions of similar properties such as intensity.
// Q2. What is thresholding?
//     Assigning pixels to classes based on whether their intensity is above or below a threshold.
// Q3. What is Otsu's method?
//     Choosing thresholds that maximise between-class variance of the histogram.
// Q4. Write the between-class variance formula.
//     sigma_B^2 = sum_k w_k (mu_k - mu_T)^2.
// Q5. Why use PSO for multi-level thresholding?
//     Exhaustive search grows as 256^k for k thresholds; PSO finds good values quickly.
// Q6. What does each particle represent?
//     A pair of thresholds (T1, T2).
// Q7. Why is T1 >= T2 given fitness 0?
//     It does not create three valid classes.
// Q8. What is an image histogram?
//     Count of pixels for each intensity level 0-255.
// Q9. What are w_k and mu_k?
//     Class probability (fraction of pixels) and class mean intensity.
// Q10. Is this maximisation or minimisation?
//     Maximisation of between-class variance.
// Q11. Equivalent criterion to maximising between-class variance?
//     Minimising within-class variance.
// Q12. Why is noise added to the synthetic image?
//     To simulate real images where intensities vary around a region mean.
// Q13. How is the segmented image displayed?
//     Each pixel is replaced by a symbol for its class.
// Q14. How are thresholds kept valid?
//     Clamping to the range 0 to 255.
// Q15. Name another segmentation method.
//     k-means clustering, region growing, watershed, edge-based methods.
// Q16. Where is this used in medical imaging?
//     Separating tissue, organs or tumours from the background in scans.
