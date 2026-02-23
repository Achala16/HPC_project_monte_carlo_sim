// openmp_option_pricing.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

double rand_normal(unsigned int *seed) {
    double U1 = (rand_r(seed) + 1.0) / (RAND_MAX + 1.0);
    double U2 = (rand_r(seed) + 1.0) / (RAND_MAX + 1.0);
    return sqrt(-2 * log(U1)) * cos(2 * M_PI * U2);
}

int main() {
    int N = 10000000;
    double S0 = 100.0, K = 100.0, r = 0.05, sigma = 0.2, T = 1.0;
    double sum = 0.0;

    double start = omp_get_wtime();

    #pragma omp parallel
    {
        unsigned int seed = omp_get_thread_num();
        #pragma omp for reduction(+:sum)
        for (int i = 0; i < N; i++) {
            double Z = rand_normal(&seed);
            double ST = S0 * exp((r - 0.5 * sigma * sigma) * T + sigma * sqrt(T) * Z);
            sum += fmax(ST - K, 0);
        }
    }

    double end = omp_get_wtime();

    double price = exp(-r * T) * (sum / N);
    printf("Option Price: %f\n", price);
    printf("Time taken: %f seconds\n", end - start);
    return 0;
}
