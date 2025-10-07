#include <stdio.h>
#include <math.h>

int main() {
    double x = 1.5, y = 3.5;
    double x_new, y_new;
    double eps = 1e-6;
    int iter = 0;

    printf("=== Metode Iterasi Titik Tetap (Seidel) ===\n");
    do {
        x_new = sqrt(10 - x * y);
        y_new = sqrt((57 - y) / (3 * x_new)); // pakai x baru
        iter++;
        printf("Iterasi %d: x = %.6f, y = %.6f\n", iter, x_new, y_new);

        if (fabs(x_new - x) < eps && fabs(y_new - y) < eps)
            break;

        x = x_new;
        y = y_new;
    } while (iter < 100);

    printf("Hasil akhir: x = %.6f, y = %.6f (iterasi = %d)\n", x, y, iter);
    return 0;
}

