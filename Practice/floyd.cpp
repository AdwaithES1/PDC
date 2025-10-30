#include <iostream>
#include <vector>
#include <algorithm> // For std::min
#include <iomanip>   // For std::setw
#include <omp.h>

const int INF = 99999;

void printMatrix(const std::vector<std::vector<int>>& dist) {
    int V = dist.size();
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (dist[i][j] == INF) {
                std::cout << std::setw(5) << "INF";
            } else {
                std::cout << std::setw(5) << dist[i][j];
            }
        }
        std::cout << std::endl;
    }
}

/**
 * @brief Runs the Floyd-Warshall algorithm in parallel using OpenMP.
 * @param graph The initial adjacency matrix, which will be updated in-place.
 */
void floydWarshallParallel(std::vector<std::vector<int>>& graph) {
    int V = graph.size();

    for (int k = 0; k < V; ++k) {
        // both the 'i' and 'j' loops as one large parallel region.
        #pragma omp parallel for collapse(2)
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                
                if (graph[i][k] != INF && graph[k][j] != INF) {
                    
                    graph[i][j] = std::min(graph[i][j], graph[i][k] + graph[k][j]);
                }
            }
        }
    }
}

int main() {
    int V = 4;
    std::vector<std::vector<int>> graph = {
        {0,   5,   INF, 10},
        {INF, 0,   3,   INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };

    std::cout << "Original distance matrix:" << std::endl;
    printMatrix(graph);
    
    double start_time = omp_get_wtime();
    floydWarshallParallel(graph);
    double end_time = omp_get_wtime();

    std::cout << "\nShortest path matrix (All-Pairs):" << std::endl;
    printMatrix(graph);
    
    std::cout << "\nFloyd-Warshall Time: " << (end_time - start_time) * 1000.0 << " ms" << std::endl;
    std::cout << "Executed with " << omp_get_max_threads() << " threads." << std::endl;

    return 0;
}