/* =====================================================================
 * Lab: Monte Carlo estimation of pi and of a definite integral (in C)
 * Compile:  gcc monte_carlo_lab.c -o monte_carlo_lab -lm
 * Run:      ./monte_carlo_lab        (Windows: monte_carlo_lab.exe)
 * ===================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Uniform random number in [0, 1] */
double uniform01(void) {
    return (double)rand() / RAND_MAX;
}

/* Uniform random number in [a, b] */
double uniform_ab(double a, double b) {
    return a + (b - a) * uniform01();
}

/* ---------------------------------------------------------------------
 * PART 1: pi ~= 4 * (points inside quarter circle) / N
 * --------------------------------------------------------------------- */
double estimate_pi(long N) {
    return 0.0;  /* TODO: implement this function */
}

/* ---------------------------------------------------------------------
 * PART 2: definite integral I = integral_a^b f(x) dx
 * --------------------------------------------------------------------- */
double f1(double x) { return exp(-x * x); }   /* integral 0..1  ~= 0.746824 */
double f2(double x) { return sin(x); }        /* integral 0..pi  = 2        */

/* Sample-mean method: I ~= (b - a) * average of f(U) */
double mc_integral_mean(double (*f)(double), double a, double b, long N) {
    return 0.0;  /* TODO: implement this function */
}

/* Hit-or-miss method: I ~= (b - a) * M * fraction of points under f
 * (requires 0 <= f(x) <= M on [a, b]) */
double mc_integral_hit(double (*f)(double), double a, double b, double M, long N) {
    return 0.0;  /* TODO: implement this function */
}

int main(void) {
    long Ns[] = {100, 1000, 10000, 100000, 1000000};
    int k, n = sizeof(Ns) / sizeof(Ns[0]);
    const double exact1 = 0.746824132812427;  /* (sqrt(pi)/2) * erf(1) */
    const double exact2 = 2.0;

    srand(42);   /* fixed seed -> reproducible results; use srand(time(NULL)) for new ones */

    printf("PART 1: Monte Carlo estimate of pi\n");
    printf("%10s %12s %12s\n", "N", "pi_hat", "abs_error");
    for (k = 0; k < n; k++) {
        double p = estimate_pi(Ns[k]);
        printf("%10ld %12.6f %12.6f\n", Ns[k], p, fabs(p - M_PI));
    }

    printf("\nPART 2: Monte Carlo definite integrals\n");
    printf("Example 1: f(x) = exp(-x^2) on [0,1], exact = %.6f\n", exact1);
    printf("%10s %12s %12s %12s\n", "N", "mean_est", "hit_miss", "err_mean");
    for (k = 0; k < n; k++) {
        double m = mc_integral_mean(f1, 0.0, 1.0, Ns[k]);
        double h = mc_integral_hit(f1, 0.0, 1.0, 1.0, Ns[k]);
        printf("%10ld %12.6f %12.6f %12.6f\n", Ns[k], m, h, fabs(m - exact1));
    }

    printf("\nExample 2: f(x) = sin(x) on [0,pi], exact = %.6f\n", exact2);
    printf("%10s %12s %12s %12s\n", "N", "mean_est", "hit_miss", "err_mean");
    for (k = 0; k < n; k++) {
        double m = mc_integral_mean(f2, 0.0, M_PI, Ns[k]);
        double h = mc_integral_hit(f2, 0.0, M_PI, 1.0, Ns[k]);
        printf("%10ld %12.6f %12.6f %12.6f\n", Ns[k], m, h, fabs(m - exact2));
    }
    return 0;
}