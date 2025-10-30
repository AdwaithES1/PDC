#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>
using namespace std;

void oddEvenSort(vector<int>& array) {
    int n = array.size();
    bool sorted = false;

    while (!sorted) {
        sorted = true;

        // Odd phase
        #pragma omp parallel for shared(array, n) reduction(&&:sorted)
        for (int i = 1; i < n - 1; i += 2) {
            if (array[i] > array[i + 1]) {
                swap(array[i], array[i + 1]);
                sorted = false;
            }
        }

        // Even phase
        #pragma omp parallel for shared(array, n) reduction(&&:sorted)
        for (int i = 0; i < n - 1; i += 2) {
            if (array[i] > array[i + 1]) {
                swap(array[i], array[i + 1]);
                sorted = false;
            }
        }
    }
}

int main() {
    vector<int> array = {3, 10, 4, 5, 2, 10, 11, 23, 4, 23, 23, 3, 5};
    oddEvenSort(array);
    int n = array.size();

    cout << "Sorted array:\n";
    for (int i = 0; i < n; i++)
        cout << array[i] << " ";
    cout << endl;

    return 0;
}

