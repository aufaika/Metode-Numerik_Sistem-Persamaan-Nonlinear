#include <stdio.h>
#include <math.h>

int main() {
    double x = 1.5, y = 3.5;
    double x_new, y_new;
    double eps = 1e-6;
    int iter = 0;

    printf("=== Metode Iterasi Titik Tetap (Jacobi) ===\n");

    do {
        double temp1 = 10 - x * y;
        double temp2 = (57 - y) / (3 * x);

        // Jacobi: keduanya pakai nilai lama
        if (temp1 < 0 || temp2 < 0) {
            printf("Iterasi %d menghasilkan akar negatif → divergen.\n", iter + 1);
            break;
        }

        x_new = sqrt(temp1);
        y_new = sqrt(temp2);

        iter++;
        printf("Iterasi %d: x = %.6f, y = %.6f\n", iter, x_new, y_new);

        if (fabs(x_new - x) < eps && fabs(y_new - y) < eps)
            break;

        // update di akhir (baru keduanya)
        x = x_new;
        y = y_new;

    } while (iter < 100);

    printf("Hasil akhir (mungkin divergen): x = %.6f, y = %.6f (iterasi = %d)\n", x, y, iter);
    return 0;
}
