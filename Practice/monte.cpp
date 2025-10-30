#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>
#include <random>
#include <omp.h>
using namespace std;
int main(){
omp_set_num_threads(5);

long long total_Points;
cout << "Enter N \n";
cin >> total_Points;
long long points_in_circle = 0;
cout << "\n";
vector<long long> thread_counts;
#pragma omp parallel 
{

int tid = omp_get_thread_num();
#pragma omp single
{
int num_threads = omp_get_num_threads();
thread_counts.resize(num_threads);
}
mt19937 generator(time(NULL)+tid);
uniform_real_distribution<double> dist(0.0,1.0);
long long local_points_in_circle =0;
#pragma omp for
for(long long i = 0;i < total_Points;i++){
double x = dist(generator);
double y = dist(generator);
if(x*x + y*y <=1){
local_points_in_circle++;
}
thread_counts[tid] = local_points_in_circle;

}
}
long long thread_sum;
for(int i =0;i<5;i++){
thread_sum += thread_counts[i];
}
double pi = 4*(double)thread_sum / (double)total_Points;
cout << "\n" << pi << "\n";
}

