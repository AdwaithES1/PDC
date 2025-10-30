#include <iostream>
#include <cstdlib>
#include <omp.h>
#include <algorithm>
#include <cstdio>
#include <vector>
using namespace std;
void oddEvenSort(vector<int>& array){
int n = array.size();
bool sorted = false;
while(!sorted){
sorted = true;
bool phase_sorted = true;
#pragma omp parallel  for reduction(&&:phase_sorted)
for(int i = 0;i<n-1;i+=2){
if(array[i]>array[i+1]){
swap(array[i],array[i+1]);
sorted = false;
}

sorted = sorted && phase_sorted;
}

#pragma omp parallel for reduction(&&:phase_sorted)
for(int i=1;i<n-1;i+=2){
if(array[i]>array[i+1]){
swap(array[i],array[i+1]);
sorted = false;
}
sorted = sorted && phase_sorted;
}

}

}
int main(){
vector<int> array = {3,10,4,5,2,10,11,23,4,23,23,3,5};
oddEvenSort(array);
int n=array.size();
cout << n << "\n";
for(int i =0;i<n;i++){
cout << array[i] << " ";
}
return 0;

}
