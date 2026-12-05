#ifndef ADJACENCYMATRIX_H
#define ADJACENCYMATRIX_H

#include "DynamicArray.h"
using namespace std;

class AdjacencyMatrix {
public:
    AdjacencyMatrix(int &numVert) : matrix(numVert) {
        numVerticies = numVert;
        for (int i = 0; i<= numVerticies-1; i++){
            matrix[i].changeSize(numVerticies);
            for (int j = 0; j<= numVerticies-1; j++){
                matrix[i][j] = 0; 
            }
        }
    }
bool addEdge (int u, int v){
    if ((u > numVerticies-1 || u < 0) || (v > numVerticies-1 || v < 0)) return false;
    matrix[u][v] = 1;
    matrix[v][u] = 1; 
    return true; 
}
bool getEdge (int u, int v, int&value) {
    if ((u > numVerticies-1 || u<0) || (v> numVerticies-1 || v<0)) return false;
    value = matrix[u][v];
    return true;
}
bool hasEdge (int u, int v) {
    if ((u > numVerticies-1 || u<0) || (v> numVerticies-1 || v<0)) return false;
    if (matrix[u][v] == 0) return false; 
    else return true; 
}
bool getNeighbors(int u){
    if (u > numVerticies-1 || u<0) return false;
    else{
    bool firstNeighbor = true;
    for (int v = 0; v <= numVerticies-1; v++){
       if (matrix[u][v] == 1){
          if (!firstNeighbor) cout << ", "; //this is for formatting so the list doesn't have an extra comma
          cout << v;  
          firstNeighbor = false; 
       } 
    }
    cout << "\n";
    return true; 
}
}
int sumNeighbors(int u){ //for the getting all neighbors test
    int sum =0;
    if (u > numVerticies-1 || u<0) return dummy;
    for (int v = 0; v <= numVerticies-1; v++){
       if (matrix[u][v] == 1){
          sum = sum + v;  
       } 
    }
    return sum; 
}

private:
int dummy = -1; //for invalid choices in sumNeighbors
int numVerticies; 
DynamicArray<DynamicArray<int>> matrix; 


};
#endif