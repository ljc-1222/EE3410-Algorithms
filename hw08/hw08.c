// EE3410 HW08 Minimum-Cost Spanning Tree
// 111061220, 林進成
// 2025/04/28

#include <stdio.h>        // Standard I/O.
#include <stdlib.h>       // Standard library.
#include <string.h>       // string functions
#include <sys/time.h>     // For gettimeofday().

typedef struct Edge {
    int v1;
    int v2;
    double w;
} Edge;

int E, V;       // Number of edges(E) and vertices(V).
Edge *G, *T;    // The graph(G) and its minimum-cost spanning tree(T).
Edge *G_temp;   // The original graph (G changes after applying Kruskal).
int *p;         // Array for storing the parent of each vertex.
double mincost; // The cost of the spanning tree T.
int R = 100;    // Number of repetitions.
double t;       // Average CPU time Kruskal() taking.

// Read the graph data from standard input.
void readGraph(void);

// Get the current time in seconds.
double GetTime(void);

// Copy the original graph to the working graph.
void CopyGraph(void);

// Kruskal's algorithm to find the minimum-cost spanning tree.
void Kruskal(void);

// Heapify G[i:n]
void Heapify(int i, int n);

// Remove the minimum edge from the heap.
Edge HeapRmMin(int n);

// Find the root of the set containing vertex i.
int Find(int i);

// Union the sets containing vertices i and j.
void Union(int i, int j);

// Print the result of the Kruskal algorithm.
void PrintResult(void);

int main(void)
{
    int i;                     // Loop index for repetitions.

    readGraph();               // Read the graph data from standard input.

    t = GetTime();             // Record the start time.

    for (i = 0; i < R; i++) {  // Repeat the Kruskal algorithm R times.
        CopyGraph();           // Copy the original graph to the working graph.
        Kruskal();             // Execute Kruskal's algorithm to find the MST.
    }

    t = (GetTime() - t) / R;   // Calculate the average execution time.

    PrintResult();             // Print the results.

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
    T = (Edge*)malloc((V - 1) * sizeof(Edge));

    // Allocate memory for the parent array.
    p = (int*)malloc(V * sizeof(int));
}

void CopyGraph(void)
{
    int i; // Loop index.

    // Copy the original graph to the working graph.
    for (i = 0; i < E; i++) G[i] = G_temp[i];
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time.

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds
}

void Kruskal(void)
{
    int i;                     // Loop index.
    int n;                     // Last index in the heap.
    int j, k;                  // Loop indices for the vertices.
    Edge min;                  // Minimum edge in the heap.

    // Initialize the graph G as a min-heap.
    for (i = (E - 1) / 2; i > -1; i--)
        Heapify(i, E - 1);

    for (i = 0; i < V; i++)    // Initialize the parent array.
        p[i] = -1;

    i = 0;                     // Initialize the MST edge count.
    n = E - 1;                 // Initialize the last heap index.
    mincost = 0;               // Initialize the minimum cost.

    while (i < V - 1 && n >= 0) {

        // Remove the minimum edge from the heap.
        min = HeapRmMin(n);
        n--;

        // Find the vertices of the minimum edge.
        j = Find(min.v1);
        k = Find(min.v2);

        if (j != k) {          // If the edge won't create a cycle.
            T[i].v1 = min.v1;  // Add the edge to the MST.
            T[i].v2 = min.v2;
            T[i].w = min.w;
            mincost += min.w;  // Update the minimum cost.
            Union(j, k);       // Connect j,k to the set of MST.
            i++;               // Increment the MST edge count.
        }
    }
}

void Heapify(int i, int n)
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
    Heapify(0, n - 1); // Heapify the root.

    return min;
}

int Find(int i)
{
    int r;                      // Root of the set
    int s;                      // Temporary variable to store the set
    r = i;                      // Initialize the root

    while (p[r] >= 0) r = p[r]; // Find the root of the set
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
    int i; // Loop index.

    printf("Minimum-cost spanning tree:\n");

    // Print the edges of the minimum-cost spanning tree.
    for (i = 0; i < V - 1; i++) {
        printf("  %d: <%d %d> %.2lf\n",
            i + 1, T[i].v1 + 1, T[i].v2 + 1, T[i].w);
    }

    printf("|V| = %d |E| = %d\n", V, E);
    printf("Minimum cost: %.2lf\n", mincost);
    printf("CPU time: %g seconds\n", t);
}
