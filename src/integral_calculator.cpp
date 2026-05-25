#include "integral_calculator.hpp"

gsl_rng* create_rng(unsigned int seed) {
    const gsl_rng_type* T = gsl_rng_mt19937;
    gsl_rng* rng = gsl_rng_alloc(T);
    gsl_rng_set(rng, seed);
    return rng;
}

double monte_carlo_integral_step(gsl_rng* rng, long long samples_count) {
    double sum = 0.0;

    for (long long i = 0; i < samples_count; ++i) {
        double x = gsl_rng_uniform(rng);
        sum += x * x;
    }

    return sum;
}
