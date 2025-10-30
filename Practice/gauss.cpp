#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <utility>
using namespace std;

void printMatrix(const vector<vector<double>>& A, const vector<double>& b, int n) {
    cout << "------------------------------------------" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(10) << fixed << setprecision(4) << A[i][j] << " ";
        }
        cout << "| " << setw(10) << fixed << setprecision(4) << b[i] << endl;
    }
    cout << "------------------------------------------" << endl;
}
vector<double> GaussElimination(vector<vector<double>>& A, vector<double>& b, int n){
    
    for(int k=0;k<n-1;k++){
        double max_val = abs(A[k][k]);
        int max_row = k;
        for(int i=k+1;k<n;i++){
            if(abs(A[i][k]) > max_val){
                max_val = abs(A[i][k]);
                max_row = i;
            }
        }
        if(max_val < 1e-10){
            throw runtime_error("Matrix is singular");
        }
        if(max_row != k){
        
            swap(A[k],A[max_row]);
            swap(b[k],b[max_row]);
        }
        //Factor calculation
        
        double factor;
        for(int i=k+1;i<n;i++){
            factor = A[i][k] / A[k][k];
            for(int j=k;j<n;++j){
                A[i][j] = A[i][j] - factor*A[k][j];
            }
            
                b[i] = b[i] - factor*b[k];
        }
    
    }
    vector<double> x(n);
        for(int i=n-1;i>=0;i--){
            if(abs(A[i][i]) <1e-10){
                throw runtime_error("Singular matrix");
            }
            double sum = 0.0;
            for(int j=i+1;j<n;++j){
                sum += A[i][j] * x[j];
            }
            x[i] = (b[i] - sum)/A[i][i];
        }
    return x;
    }
    

int main() {
    try {
        // Set the number of threads OpenMP should use
        // You can also set this via the OMP_NUM_THREADS environment variable
        // Let's use 4 threads 
        // Define a 3x3 system:
        // 2x + 1y - 1z = 8
        // -3x - 1y + 2z = -11
        // -2x + 1y + 2z = -3
        // Solution should be x=2, y=3, z=-1

        int n = 3;
        vector<vector<double>> A = {
            {2, 1, -1},
            {-3, -1, 2},
            {-2, 1, 2}
        };
        vector<double> b = {8, -11, -3};

        cout << "Original System [A|b]:" << endl;
        printMatrix(A, b, n);
        

        vector<double> x = GaussElimination(A, b, n);

        cout << "\nMatrix after Forward Elimination [U|b']:" << endl;
        printMatrix(A, b, n);

        cout << "\nSolution [x]:" << endl;
        for (int i = 0; i < n; ++i) {
            cout << "x[" << i << "] = " << fixed << setprecision(4) << x[i] << endl;
        }

        // --- Example of a singular matrix ---
        // cout << "\n\n--- Testing Singular Matrix ---" << endl;
        // vector<vector<double>> A_singular = {
        //     {1, 1, 1},
        //     {1, 1, 1},
        //     {2, 3, 4}
        // };
        // vector<double> b_singular = {3, 4, 9};
        // printMatrix(A_singular, b_singular, n);
        // gaussianEliminationParallel(A_singular, b_singular, n);


    } catch (const runtime_error& e) {
        cerr << "\nError: " << e.what() << endl;
        return 1; // Indicate failure
    }

    return 0; // Indicate success
}
