#ifndef ADJACENCYMATRIX_H
#define ADJACENCYMATRIX_H

#include "DynamicArray.h"
using namespace std;

class AdjacencyMatrix {
public:
    AdjacencyMatrix(int &numVert) : matrix(numVert) {
        numVerticies = numVert;
        for (int i = 0; i<= numVert-1; i++){
            matrix[i].changeSize(numVerticies);
        }
    }
    
private:
int numVerticies; 
DynamicArray<DynamicArray<int>> matrix; 


};
#endif