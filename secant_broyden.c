#include <stdio.h>
#include <math.h>

// Fungsi sistem nonlinier
double f1(double x, double y) {
    return x*x + x*y - 10;
}

double f2(double x, double y) {
    return y + 3*x*y*y - 57;
}

int main() {
    // Tebakan awal
    double x0 = 1.5, y0 = 3.5;
    double x1 = 1.9, y1 = 2.7;

    double f1x0, f2x0, f1x1, f2x1;
    double J11, J12, J21, J22, detJ;
    double dx, dy, eps = 1e-6;
    int iter = 0, max_iter = 100;

    printf("=== Metode Secant (Broyden Approximation) ===\n");

    do {
        // Evaluasi fungsi pada dua titik
        f1x0 = f1(x0, y0);
        f2x0 = f2(x0, y0);
        f1x1 = f1(x1, y1);
        f2x1 = f2(x1, y1);

        // Pendekatan turunan numerik (Jacobian Secant)
        J11 = (f1(x1 + 1e-4, y1) - f1x1) / 1e-4;
        J12 = (f1(x1, y1 + 1e-4) - f1x1) / 1e-4;
        J21 = (f2(x1 + 1e-4, y1) - f2x1) / 1e-4;
        J22 = (f2(x1, y1 + 1e-4) - f2x1) / 1e-4;

        // Determinan Jacobian
        detJ = J11*J22 - J12*J21;
        if (fabs(detJ) < 1e-12) detJ = 1e-12;

        // Koreksi nilai x dan y
        dx = (-f1x1*J22 + f2x1*J12) / detJ;
        dy = (-f2x1*J11 + f1x1*J21) / detJ;

        // Update titik lama ke titik baru
        x0 = x1;
        y0 = y1;
        x1 += dx;
        y1 += dy;
        iter++;

        printf("Iterasi %d: x = %.6f, y = %.6f, dx = %.8e, dy = %.8e\n",
               iter, x1, y1, dx, dy);

        if (fabs(dx) < eps && fabs(dy) < eps) {
            printf("=> Sudah konvergen pada iterasi ke-%d.\n", iter);
            break;
        }

    } while (iter < max_iter);

    printf("Hasil akhir: x = %.6f, y = %.6f (iterasi = %d)\n", x1, y1, iter);
    return 0;
}
