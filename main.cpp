#include <iostream>
#include <fstream>
#include "LinkedList.h"
#include "DynamicArray.h"
#include "AdjacencyMatrix.h"
#include "AdjacencyList.h"

using namespace std;

int main(){
//Matrix test

 ifstream data("facebook_combined.txt");
if (!data) {cerr << "Can't open file"; return 0;};
 int u, v; 
int maxUsers = -1; 

while (data >> u >> v){
    if (u < 0 || v < 0){
        cerr<< "User IDs need to be non-negative integers"; 
        return 0;
    } 
    if (u > maxUsers) maxUsers = u;
    if (v > maxUsers) maxUsers = v; 
}
data.clear(); //gets rid of flags
data.seekg(0); //returns the file stream to the start

int users = maxUsers+1; 
/* AdjacencyMatrix Matrix(users); 
 while (data >> u >> v){
    Matrix.addEdge(u, v);
}

Matrix.getNeighbors(0);
cout << "\n\n\n"; */

//list test

AdjacencyList AdjList(users);

while (data >> u>>v) {
    AdjList.addEdge(u, v); 
}

//AdjList.getNeighbors(0);
//cout << AdjList.hasEdge(0,0);


return 0;
}