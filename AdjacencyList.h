#ifndef ADJACENCYLIST_H
#define ADJACENCYLIST_H

#include "DynamicArray.h"
#include "LinkedList.h"

using namespace std;

class AdjacencyList{
public: 
    AdjacencyList(int users) : AdjList(users) {
        numVerticies = users;  
    }
    bool addEdge(int u, int v){
        if ((u > numVerticies-1 || u < 0) || (v > numVerticies-1 || v < 0)) return false;
        AdjList[u].insert(v);
        AdjList[v].insert(u);
        return true; 
    }
    bool hasEdge (int u, int v) {
        if ((u > numVerticies-1 || u<0) || (v> numVerticies-1 || v<0)) return false;
        return AdjList[u].find(v);
    }

    bool getNeighbors(int u){
        if (u<0 || u >numVerticies-1) return false;
        AdjList[u].display(); return true; 
    }
    int sumNeighbors(int u){ // for the get all neighbors part
        if (u<0 || u >numVerticies-1) return dummy; // they dont even exist
        int v;
        int sum = 0;
        if (!AdjList[u].getFirst(v)) return 0; //they got no neighbors
        sum = sum + v;
        while (AdjList[u].getNext(v)){
            sum = sum + v;
        }
        return sum; 
    }
private: 
    int dummy = -1; //for invalid choices in sumNeighbors
    DynamicArray<LinkedList<int>> AdjList;
    int numVerticies; 
};



#endif