#include <iostream>
#include <omp.h>
#include <random>    // This header provides std::mt19937
#include <iomanip>   // For std::setprecision

int main() {
    long long num_trials = 100000000; // 100 million trials
    long long total_hits = 0;

    double start_time = omp_get_wtime();
    std::random_device rd;
    #pragma omp parallel reduction(+:total_hits)
    {
        std::mt19937 generator(rd() + omp_get_thread_num());
        std::uniform_real_distribution<double> distribution(0.0, 1.0);

        #pragma omp for
        for (long long i = 0; i < num_trials; ++i) {
            // Generate a random (x, y) point
            double x = distribution(generator);
            double y = distribution(generator);

            if (x * x + y * y <= 1.0) {
                total_hits++; // This adds to the thread's private counter
            }
        }
    } // The reduction (summing) happens automatically here

    double pi_estimate = 4.0 * (double)total_hits / (double)num_trials;
    double end_time = omp_get_wtime();

    std::cout << "--- Monte Carlo Pi Estimation (with mt19937) ---" << std::endl;
    std::cout << "Trials:     " << num_trials << std::endl;
    std::cout << "Hits:       " << total_hits << std::endl;
    std::cout << "Pi Estimate: " << std::setprecision(10) << pi_estimate << std::endl;
    std::cout << "Threads:    " << omp_get_max_threads() << std::endl;
    std::cout << "Time:       " << (end_time - start_time) * 1000.0 << " ms" << std::endl;

    return 0;
}