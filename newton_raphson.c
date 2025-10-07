#include <stdio.h>
#include <math.h>

int main() {
    // Tebakan awal
    double x = 1.5, y = 3.5;
    double f1, f2, J11, J12, J21, J22, detJ;
    double dx, dy, eps = 1e-6;
    int iter = 0, max_iter = 100;

    printf("=== Metode Newton-Raphson ===\n");

    do {
        // Fungsi non-linear
        f1 = x*x + x*y - 10;           // f1(x,y) = x² + xy - 10
        f2 = y + 3*x*y*y - 57;         // f2(x,y) = y + 3xy² - 57

        // Jacobian (turunan parsial)
        J11 = 2*x + y;                 // ∂f1/∂x
        J12 = x;                       // ∂f1/∂y
        J21 = 3*y*y;                   // ∂f2/∂x
        J22 = 1 + 6*x*y;               // ∂f2/∂y

        // Determinan Jacobian
        detJ = J11*J22 - J12*J21;

        if (fabs(detJ) < 1e-12) {
            printf("Determinant mendekati nol → sistem singular.\n");
            break;
        }

        // Koreksi (pakai aturan Cramer)
        dx = (-f1*J22 + f2*J12) / detJ;
        dy = (-f2*J11 + f1*J21) / detJ;

        // Update nilai x dan y
        x += dx;
        y += dy;
        iter++;

        // Cetak tiap iterasi
        printf("Iterasi %d: x = %.6f, y = %.6f, dx = %.8e, dy = %.8e\n",
               iter, x, y, dx, dy);

        // Kondisi berhenti
        if (fabs(dx) < eps && fabs(dy) < eps) {
            printf("=> Sudah konvergen pada iterasi ke-%d.\n", iter);
            break;
        }

    } while (iter < max_iter);

    printf("Hasil akhir: x = %.6f, y = %.6f (iterasi = %d)\n", x, y, iter);
    return 0;
}
