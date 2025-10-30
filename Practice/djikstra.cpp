#include <iostream>
#include <cstdlib>
#include <omp.h>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
#define INF 999
int minIndec(vector<double> dist,vector<bool> visited, int V){
int minVal = INF;
int minIndex = -1;

int local_min_val = INF;
int local_minIndex = -1;

#pragma omp parallel private(local_min_val,local_minIndex)
{
local_min_val = INF;
local_minIndex = -1;

#pragma omp for nowait
for(int v=0;v<V;v++){
if(!visited[v] && dist[v] <= local_min_val){
local_min_val = dist[v];
local_minIndex = v;
}
}
#pragma omp critical
{
if(local_min_val<minVal){
minVal = local_min_val;
minIndex = local_minIndex;
}
}
}
return minIndex;
}

vector<double> djikstra(vector<vector<double>>& graph , int src){
int V = graph.size();
vector<double> dist(V,INF);
vector<bool> visited(V, false);
dist[src] = 0;
for(int i=0;i<V;i++){
int u = minIndec(dist,visited,V);
if(u == -1){
break;
}
visited[u] = true;

#pragma omp for
for(int v=0;v<V;v++){
if(!visited[v] && dist[u] + graph[u][v] < dist[v] && graph[u][v] && dist[u] != INF){
dist[v] = dist[u]+graph[u][v];
}
}
}
return dist;
}

int main(){
int V=9;
int src = 0;
vector<vector<double>> graph = {
{0, 4, 0, 0, 0, 0, 0, 8, 0},
        {4, 0, 8, 0, 0, 0, 0, 11, 0},
        {0, 8, 0, 7, 0, 4, 0, 0, 2},
        {0, 0, 7, 0, 9, 14, 0, 0, 0},
        {0, 0, 0, 9, 0, 10, 0, 0, 0},
        {0, 0, 4, 14, 10, 0, 2, 0, 0},
        {0, 0, 0, 0, 0, 2, 0, 1, 6},
        {8, 11, 0, 0, 0, 0, 1, 0, 7},
        {0, 0, 2, 0, 0, 0, 6, 7, 0}

};

vector<double> dist;
dist = djikstra(graph, src);
for(int i=0;i<V;i++){
cout <<dist[i] << "\n"; 
}
}
