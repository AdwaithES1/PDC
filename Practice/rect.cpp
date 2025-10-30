#include <iostream>
#include <omp.h>
#include <cmath>     // For std::sqrt
#include <iomanip>   // For std::setprecision

int main() {
    long long num_rects = 100000000; // 100 million rectangles
    double total_sum = 0.0;
    double dx = 1.0 / (double)num_rects; // Width of one rectangle

    double start_time = omp_get_wtime();

    #pragma omp parallel for reduction(+:total_sum)
    for (long long i = 0; i < num_rects; ++i) {
        // Find the midpoint of the rectangle
        double x_mid = (i + 0.5) * dx;
        
        // Calculate the height
        double height = std::sqrt(1.0 - x_mid * x_mid);
        
        total_sum += height; 
    }
    double pi_estimate = 4.0 * total_sum * dx;
    double end_time = omp_get_wtime();

    std::cout << "--- Rectangle Rule Pi Estimation ---" << std::endl;
    std::cout << "Rectangles: " << num_rects << std::endl;
    std::cout << "Pi Estimate:  " << std::setprecision(10) << pi_estimate << std::endl;
    std::cout << "Threads:      " << omp_get_max_threads() << std::endl;
    std::cout << "Time:         " << (end_time - start_time) * 1000.0 << " ms" << std::endl;

    return 0;
}