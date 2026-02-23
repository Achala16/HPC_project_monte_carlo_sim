// serial.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

double rand_normal() {
    double U1 = (rand() + 1.0) / (RAND_MAX + 1.0);
    double U2 = (rand() + 1.0) / (RAND_MAX + 1.0);
    return sqrt(-2 * log(U1)) * cos(2 * M_PI * U2);
}

int main() {
    int N = 10000000;  // number of simulations
    double S0 = 100.0; // initial stock price
    double K = 100.0;  // strike price
    double r = 0.05;   // risk-free rate
    double sigma = 0.2; // volatility
    double T = 1.0;    // time to maturity

    double sum = 0.0;

    clock_t start = clock();
    for (int i = 0; i < N; i++) {
        double Z = rand_normal();
        double ST = S0 * exp((r - 0.5 * sigma * sigma) * T + sigma * sqrt(T) * Z);
        sum += fmax(ST - K, 0);
    }
    clock_t end = clock();

    double price = exp(-r * T) * (sum / N);
    printf("Option Price: %f\n", price);
    printf("Time taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
