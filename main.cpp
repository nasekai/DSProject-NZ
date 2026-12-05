#include <iostream>
#include <fstream>
#include "LinkedList.h"
#include "DynamicArray.h"
#include "AdjacencyMatrix.h"
#include "AdjacencyList.h"
#include <chrono>

using namespace std;

struct edge{
    int u;
    int v;
};

int main(){
//getting dataset
ifstream data("facebook_combined.txt");
if (!data) {cerr << "Can't open file"; return 0;}; //error if the file cant open
 int u, v; 
int maxUsers = -1; 
int numEdges = 0;

while (data >> u >> v){
    if (u < 0 || v < 0){
        cerr<< "User IDs need to be non-negative integers"; 
        return 0;
    } 
    if (u > maxUsers) maxUsers = u;
    if (v > maxUsers) maxUsers = v; // getting the highest number user so we can use it to add one to get the total amount of users
    numEdges++;         // getting the number of edges. this while loop runs every line and every line is a connection, so it's convenient for us to get both
}

data.clear(); //gets rid of flags
data.seekg(0); //returns the file stream to the start

int users = maxUsers+1; 
DynamicArray<edge> edges(numEdges); //used instead of directly loading the files into the data structures so in the
                                    // construciton test we're strictly testing the data structures and not also the time to input from the file
int i = 0;
while (data >> u >> v){ //loading pairs into each edge struct in the dynamic array
    edges[i].u = u;
    edges[i].v = v; 
    i++;
}
cout <<"Number of Users: "<< users <<"\n";
cout <<"Number of Edges: "<< numEdges<< "\n\n";


//construction time 

//adjacency matrix construction time test (milliseconds)
cout << "   -Construction Time Tests-   "<< endl;

auto start = chrono::steady_clock::now();

AdjacencyMatrix matrix(users);

for (i = 0; i <= numEdges-1; i++) matrix.addEdge(edges[i].u, edges[i].v);

auto end = chrono::steady_clock::now();
chrono::duration<double, milli> elapsed = end - start; 
cout << "Adjacency Matrix Construction Time: " << elapsed.count()<< " ms" << "\n\n"; 

//adjacency list construction time test (milliseconds)
auto start2 = chrono::steady_clock::now();

AdjacencyList list(users);

for (i = 0; i <= numEdges-1; i++) list.addEdge(edges[i].u, edges[i].v);

auto end2 = chrono::steady_clock::now();
chrono::duration<double, milli> elapsed2 = end2 - start2; 
cout << "Adjacency List Construction Time: "<< elapsed2.count()<< " ms"; 


//connection check tests


cout << "\n\n   -Connection Check Tests-   "<< endl;
//adjacency matrix connection check test
int foundMatrixCon = 0;
auto start3 = chrono::steady_clock::now();

for (i = 0; i <= numEdges-1; i++){
    if (matrix.hasEdge(edges[i].u, edges[i].v)){
        foundMatrixCon++;
    }
} 

auto end3 = chrono::steady_clock::now();
chrono::duration<double, milli> totalMilli = end3 - start3; 
chrono::duration<double, nano> totalNano = end3 - start3; 
double nsPerOp = totalNano.count() / numEdges; 
cout << "Adjacency Matrix:\n" << "Total Time: "<< totalMilli.count() <<" ms" << endl
<< "Average Operation Time: " << nsPerOp<< " ns/op\n"<< "Connections Found: "<< foundMatrixCon<< "\n\n"; 

//adjacency list connection check test
int foundListCon = 0;
auto start4 = chrono::steady_clock::now();

for (i = 0; i <= numEdges-1; i++){
    if (list.hasEdge(edges[i].u, edges[i].v)){
         foundListCon++;
    }
} 

auto end4 = chrono::steady_clock::now();
chrono::duration<double, milli> totalMilli2 = end4 - start4; 
chrono::duration<double, nano> totalNano2 = end4 - start4; 
double nsPerOp2 = totalNano2.count() / numEdges; 
cout << "Adjacency List:\n" << "Total Time: "<< totalMilli2.count() <<" ms" << endl
<< "Average Operation Time: " << nsPerOp2<< " ns/op\n"<< "Connections Found: "<< foundListCon<< "\n\n"; 

//memory usage
//matrix memory usage

cout << "\n\n   -Estimated Memory Requirement Comparison-   "<< endl;
size_t matrixMemory = (users * users * sizeof(int)) // measures each individual integer //size_t is a type like int but meant for storing sizes of objects and its 8bytes
                    +  (users * sizeof(DynamicArray<int>)) //measures the size of the dynamic array object itself "users" times because that's how many there are
                    + (sizeof(DynamicArray<DynamicArray<int>>)); //measures the size of a dynamicarray of type dynamic array
cout << "Adjacency Matrix:\n" << "Memory Usage: " << matrixMemory << " bytes\n\n";
size_t listMemory = (sizeof(DynamicArray<LinkedList<int>>))
                    + (users * sizeof(LinkedList<int>))
                    + (2 *numEdges * sizeof(Node<int>));
cout << "Adjacency List:\n" << "Memory Usage: " << listMemory << " bytes\n\n";

// Finding all neighbors test

cout << "\n\n   -Finding all Neighbors Test-   "<< endl;
//adjacency matrix
int total = 0;
auto start5 = chrono::steady_clock::now();

for (i = 0; i <= users-1; i++){
    total = total + matrix.sumNeighbors(i);
} 

auto end5 = chrono::steady_clock::now();
chrono::duration<double, milli> totalMilli3 = end5 - start5;
cout << "\n Adjacency Matrix:\n" << "Time required: " << totalMilli3.count() << " ms" <<endl
    << "Total: " << total << "\n";

//adjacency list
int total2 = 0;
auto start6 = chrono::steady_clock::now();

for (i = 0; i <= users-1; i++){
    total2 = total2 + list.sumNeighbors(i);
} 

auto end6 = chrono::steady_clock::now();
chrono::duration<double, milli> totalMilli4 = end6 - start6;
cout << "\n\n Adjacency List:\n" << "Time required: " << totalMilli4.count() << " ms" <<endl
    << "Total: " << total2 << "\n";


return 0;
}