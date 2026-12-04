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
private: 
    DynamicArray<LinkedList<int>> AdjList;
    int numVerticies; 
};



#endif