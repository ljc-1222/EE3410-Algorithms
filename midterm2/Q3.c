// Q3 EE3410 Algorithms midterm exam 2
// u111061220, 林進成
// 2025/05/05

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Edge {
    int v1;
    int v2;
    double w;
} Edge;

int E, V;       // Number of edges(E) and vertices(V).
Edge *G, *TMin, *TMax;    // The graph(G) and its minimum-cost spanning tree(T).
Edge *G_temp;   // The original graph (G changes after applying Kruskal).
int *p;         // Array for storing the parent of each vertix.
double mincost, maxcost; // The cost of the spanning tree T.
double WMax, WMin;

// Read the graph data from standard input.
void readGraph(void);

// Copy the original graph to the working graph.
void CopyGraph(void);

// Kruskal's algorithm to find the minimum-cost spanning tree.
void KruskalMax();

void KruskalMin();

// Heapify G[i:n]       
void HeapifyMin(int i, int n);

void HeapifyMax(int i, int n);

// Remove the minimum edge from the heap.
Edge HeapRmMin(int n);

Edge HeapRmMax(int n);

// Find the root of the set containing vertex i.
int Find(int i);

// Union the sets containing vertices i and j.
void Union(int i, int j);

// Print the result of the Kruskal algorithm.
void PrintResult();

int main(void) 
{
    readGraph();               // Read the graph data from standard input.

	CopyGraph();           // Copy the original graph to the working graph.
	KruskalMax();             // Execute Kruskal's algorithm to find the MST.

	CopyGraph();           // Copy the original graph to the working graph.
	KruskalMin();             // Execute Kruskal's algorithm to find the MST.

    PrintResult();             // Print the results, including the MST and performance.

    return 0;                  // Return 0 to indicate successful execution.
}

void readGraph(void)
{
    int i;                     // Loop indices.

    scanf("%d %d", &V, &E);    // Read the number of vertices and edges.

    // Allocate memory for the graph.
    G = (Edge*)malloc(E * sizeof(Edge)); 

    // Read each edge of the graph.
    for (i = 0; i < E; i++) {  
        scanf("%d %d %lf", &G[i].v1, &G[i].v2, &G[i].w); 
        G[i].v1 = G[i].v1 - 1; 
        G[i].v2 = G[i].v2 - 1; 
    }

    // Allocate memory for the temporary graph.
    G_temp = (Edge*)malloc(E * sizeof(Edge)); 
    
    // Copy the graph to the temporary graph.
    for (i = 0; i < E; i++) {  
        G_temp[i] = G[i];
    }

    // Allocate memory for the MST.
    TMin = (Edge*)malloc((V - 1) * sizeof(Edge)); 

	TMax = (Edge*)malloc((V - 1) * sizeof(Edge)); 

    // Allocate memory for the parent array.
    p = (int*)malloc(V * sizeof(int)); 
}

void CopyGraph(void)
{
    int i; // Loop index.

    // Copy the original graph to the working graph.
    for (i = 0; i < E; i++) G[i] = G_temp[i];
}

void KruskalMin()
{
    int i;                     // Loop index.
    int n;                     // Last heap index.
    int j, k;                  // Loop indices for the vertices.
    Edge min;                  // Minimum edge in the heap.

    // Initialize the graph G as a min-heap.
    for (i = (E - 1) / 2; i > -1; i--) 
        HeapifyMin(i, E - 1);

    for (i = 0; i < V; i++)    // Initialize the parent array.
        p[i] = -1;

    i = 0;                     // Initialize the MST edge count.
    n = E - 1;                 // Initialize the last heap index.
    mincost = 0;               // Initialize the minimum cost.
	WMax = -1;

    while (i < V - 1 && n >= 0) { // While the MST has fewer than V - 1 edges.

        // Remove the minimum edge from the heap.
        min = HeapRmMin(n);
        n--;
        // Find the vertices of the minimum edge.
        j = Find(min.v1);     
        k = Find(min.v2);      

        if (j != k) {          // If the edge won't create a cycle.
			if (min.w > WMax) WMax = min.w;
            TMin[i].v1 = min.v1;  // Add the edge to the MST.
            TMin[i].v2 = min.v2;
            TMin[i].w = min.w;
            mincost += min.w;  // Update the minimum cost.
            Union(j, k);       // Connect j,k to the set of MST.
            i++;               // Increment the MST edge count.
        }
    }
}

void HeapifyMin(int i, int n)
{
    int j;                       // Loop index.
    Edge item, temp;             // Temporary pointer.

    j = i;                       // Initialize j to i;

    while (2 * j + 2 <= n) {     // While j has a rchild.

        // If lchild < rchild, move to lchild.
        if (G[2 * j + 1].w < G[2 * j + 2].w) j = 2 * j + 1;
        // Else, j to rchild.
        else j = 2 * j + 2;           
    }
    
    // lchild exists, move to it.
    if (2 * j + 1 <= n) j = 2 * j + 1; 

    // Find place for G[i].
    while (G[i].w < G[j].w) j = (j - 1) / 2; 

    item = G[j];                 // Save G[i] to item.
    G[j] = G[i];                 // Move G[i] to G[j].

    while (j > i) {              // Move all nodes up along the path.
        j = (j - 1) / 2;         // Move to parent.
        temp = G[j];             // Swap G[j] and item.
        G[j] = item;
        item = temp;
    }
}

Edge HeapRmMin(int n) 
{
    Edge min;          // Minimum edge in the heap.

    min = G[0];        // Save the minimum edge.
    G[0] = G[n];       // Move the last edge to the root.
    HeapifyMin(0, n - 1); // Heapify the root.
    
    return min;
}

void KruskalMax()
{
    int i;                     // Loop index.
    int n;                     // Last heap index.
    int j, k;                  // Loop indices for the vertices.
    Edge max;                  // Minimum edge in the heap.

    // Initialize the graph G as a min-heap.
    for (i = (E - 1) / 2; i > -1; i--) 
        HeapifyMax(i, E - 1);

    for (i = 0; i < V; i++)    // Initialize the parent array.
        p[i] = -1;

    i = 0;                     // Initialize the MST edge count.
    n = E - 1;                 // Initialize the last heap index.
    maxcost = 0;               // Initialize the minimum cost.
	WMin = E * E;

    while (i < V - 1 && n >= 0) { // While the MST has fewer than V - 1 edges.

        // Remove the minimum edge from the heap.
        max = HeapRmMax(n);
        n--;
        // Find the vertices of the minimum edge.
        j = Find(max.v1);     
        k = Find(max.v2);      

        if (j != k) {          // If the edge won't create a cycle.
			if (max.w < WMin) WMin = max.w;
            TMax[i].v1 = max.v1;  // Add the edge to the MST.
            TMax[i].v2 = max.v2;
            TMax[i].w = max.w;
            maxcost += max.w;  // Update the minimum cost.
            Union(j, k);       // Connect j,k to the set of MST.
            i++;               // Increment the MST edge count.
        }
    }
}

void HeapifyMax(int i, int n)
{
    int j;                       // Loop index.
    Edge item, temp;             // Temporary pointer.

    j = i;                       // Initialize j to i;

    while (2 * j + 2 <= n) {     // While j has a rchild.

        // If lchild < rchild, move to lchild.
        if (G[2 * j + 1].w > G[2 * j + 2].w) j = 2 * j + 1;
        // Else, j to rchild.
        else j = 2 * j + 2;           
    }
    
    // lchild exists, move to it.
    if (2 * j + 1 <= n) j = 2 * j + 1; 

    // Find place for G[i].
    while (G[i].w > G[j].w) j = (j - 1) / 2; 

    item = G[j];                 // Save G[i] to item.
    G[j] = G[i];                 // Move G[i] to G[j].

    while (j > i) {              // Move all nodes up along the path.
        j = (j - 1) / 2;         // Move to parent.
        temp = G[j];             // Swap G[j] and item.
        G[j] = item;
        item = temp;
    }
}

Edge HeapRmMax(int n) 
{
    Edge max;          // Minimum edge in the heap.

    max = G[0];        // Save the minimum edge.
    G[0] = G[n];       // Move the last edge to the root.
    HeapifyMax(0, n - 1); // Heapify the root.
    
    return max;
}

int Find(int i)
{
    int r;                      // Root of the set
    int s;                      // Temporary variable to store the set
    r = i;                      // Initialize the root

    while (p[r]>= 0) r = p[r];  // Find the root of the set
    while (i != r) {            // Collapse the path
        s = p[i];
        p[i] = r;
        i = s;
    }
    return r;
}

void Union(int i, int j)
{
    int temp;           // Temporary variable to store the size of the set

    temp = p[i] + p[j]; // Calculate the size of the new set

    if (p[i] > p[j]) {  // If the element in the set containing i is fewer
        p[i] = j;       // Union the sets containing vertices i and j
        p[j] = temp;    // Update the size of the set containing j
    } 
    else {
        p[j] = i;       // Union the sets containing vertices i and j
        p[i] = temp;    // Update the size of the set containing i
    }
}

void PrintResult(void)
{
    printf("|V| = %d |E| = %d\n", V, E); 
    printf("Minimum cost: %.2lf ", mincost); 
	printf("Maximum weight: %.2lf\n", WMax);
	printf("Maximum cost: %.2lf ", maxcost);
	printf("Minimum weight: %.2lf\n", WMin);
}


