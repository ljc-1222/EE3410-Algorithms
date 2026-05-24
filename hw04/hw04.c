// EE3410 HW04 Network Connectivity
// 111061220, 林進成
// 2025/03/20

#include <stdio.h>     // Standard I/O
#include <stdlib.h>    // Standard library
#include <sys/time.h>  // For gettimeofday()

// Define an edge in the graph.
typedef struct edge {
    int u, v;          // Endpoints of the edge.
} Edge;

int NS;               // Number of disjoint sets
int Nrepeat = 100;    // Number of repetitions for performance testing
int V, E;             // Number of vertices and edges
Edge *G;              // Edge set of the graph
int *p;               // Array to store the parent of each node
int *R;               // Array to store the root of each node

void readGraph(void); // Read the graph from standard input
void Connect1(void);  // Connect using SetFind & SetUnion
void Connect2(void);  // Connect using SetFind & WeightedUnion
void Connect3(void);  // Connect using CollapsingFind & WeightedUnion
void Connect4(void);  // Connect using PathHalvingFind & WeightedUnion

// Union the sets containing vertices i and j
void SetUnion(int i, int j);

// Union the sets containing vertices i and j
void WeightedUnion(int i, int j);

// Find the set containing vertex i
int SetFind(int i);

// Find the set containing vertex i with collapsing rule
int CollapsingFind(int i);

// Find the set containing vertex i with path halving
int PathHalvingFind(int i);

double GetTime(void); // Get the current time in seconds

int main(void)
{
    int i;                     // Loop index
    int Ns1, Ns2, Ns3, Ns4;    // Number of disjoint sets
    double t0, t1, t2, t3, t4; // Variables for tracking CPU execution time

    readGraph();               // Read the graph from stdin

    t0 = GetTime();            // Record initial time

    if (V < 100000) {          // Skip Connect1 if the graph is too large
        for (i = 0; i < Nrepeat; i++) Connect1();
    }
    t1 = GetTime(); Ns1 = NS;  // Record time and sets for Connect1

    for (i = 0; i < Nrepeat; i++) Connect2();
    t2 = GetTime(); Ns2 = NS;  // Record time and sets for Connect2

    for (i = 0; i < Nrepeat; i++) Connect3();
    t3 = GetTime(); Ns3 = NS;  // Record time and sets for Connect3

    for (i = 0; i < Nrepeat; i++) Connect4();
    t4 = GetTime(); Ns4 = NS;  // Record time and sets for Connect4

    // Output performance results
    if (V < 100000) printf("Connect1 CPU time: %g, Disjoint sets: %d\n",
        (t1 - t0)/Nrepeat, Ns1);
    printf("Connect2 CPU time: %g, Disjoint sets: %d\n",
        (t2 - t1)/Nrepeat, Ns2);
    printf("Connect3 CPU time: %g, Disjoint sets: %d\n",
        (t3 - t2)/Nrepeat, Ns3);
    printf("Connect4 CPU time: %g, Disjoint sets: %d\n",
        (t4 - t3)/Nrepeat, Ns4);

    free(G);
    free(p);
    free(R);

    return 0;
}

// Function to get the current local time in seconds
double GetTime(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + 1e-6 * tv.tv_usec;
}

void readGraph(void)
{
    int i;                                     // Loop index
    int u, v;                                  // Vertices of the edge

    scanf("%d %d", &V, &E);                    // Read vertex and edge count

    printf("|V| = %d, |E| = %d\n", V, E);      // Print vertex and edge count

    // Allocate space for edge set
    G = (Edge *)malloc(E * sizeof(Edge));

    // Allocate space for parent array
    p = (int*)malloc(V * sizeof(int));

    // Allocate space for root array
    R = (int*)malloc(V * sizeof(int));

    for (i = 0; i < E; i++) {                  // For each edge (u, v)
        scanf("%d %d", &u, &v);                // Read the edge
        G[i].u = u - 1;                         // Store zero-based vertex u
        G[i].v = v - 1;                         // Store zero-based vertex v
    }
}

void Connect1(void)
{
    int i;                             // Loop index
    int root0, root1;                  // Roots of the sets containing u and v
    NS = V;                            // Reset the number of disjoint sets

    for (i = 0; i < V; i++) p[i] = -1; // Initialize parent array

    for (i = 0; i < E; i++) {
        // Find the root of the sets containing u and v
        root0 = SetFind(G[i].u);
        root1 = SetFind(G[i].v);

        // If u and v are in different sets, union them
        if (root0 != root1) {
            NS--;
            SetUnion(root0, root1);
        }
    }

    // Find the root of each vertex
    for (i = 0; i < V; i++) {
        R[i] = SetFind(i);
    }
}

void Connect2(void)
{
    int i;                             // Loop index
    int root0, root1;                  // Roots of the sets containing u and v
    NS = V;                            // Reset the number of disjoint sets

    for (i = 0; i < V; i++) p[i] = -1; // Initialize parent array

    for (i = 0; i < E; i++) {
        // Find the root of the sets containing u and v
        root0 = SetFind(G[i].u);
        root1 = SetFind(G[i].v);

        // If u and v are in different sets, union them
        if (root0 != root1) {
            NS--;
            WeightedUnion(root0, root1);
        }
    }

    // Find the root of each vertex
    for (i = 0; i < V; i++) {
        R[i] = SetFind(i);
    }
}

void Connect3(void)
{
    int i;                             // Loop index
    int root0, root1;                  // Roots of the sets containing u and v
    NS = V;                            // Reset the number of disjoint sets

    for (i = 0; i < V; i++) p[i] = -1; // Initialize parent array

    for (i = 0; i < E; i++) {
        // Find the root of the sets containing u and v
        root0 = CollapsingFind(G[i].u);
        root1 = CollapsingFind(G[i].v);

        // If u and v are in different sets, union them
        if (root0 != root1) {
            NS--;
            WeightedUnion(root0, root1);
        }
    }

    // Find the root of each vertex
    for (i = 0; i < V; i++) {
        R[i] = SetFind(i);
    }
}

void Connect4(void)
{
    int i;                             // Loop index
    int root0, root1;                  // Roots of the sets containing u and v
    NS = V;                            // Reset the number of disjoint sets

    for (i = 0; i < V; i++) p[i] = -1; // Initialize parent array

    for (i = 0; i < E; i++) {
        // Find the root of the sets containing u and v
        root0 = PathHalvingFind(G[i].u);
        root1 = PathHalvingFind(G[i].v);

        // If u and v are in different sets, union them
        if (root0 != root1) {
            NS--;
            WeightedUnion(root0, root1);
        }
    }

    // Find the root of each vertex
    for (i = 0; i < V; i++) {
        R[i] = SetFind(i);
    }
}

void SetUnion(int i, int j)
{
    p[i] = j; // Union the sets containing vertices i and j
}

void WeightedUnion(int i, int j)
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

int SetFind(int i)
{
    while (p[i] >= 0) i = p[i]; // Find the root of the set
    return i;
}

int CollapsingFind(int i)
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

int PathHalvingFind(int i)
{
    int r, s;               // Root of the set and its parent

    if (p[i] < 0) return i; // If i is a root, return i

    r = i;                  // r is the current vertex
    s = p[r];               // s is the parent of r

    while (p[s] >= 0) {     // While s is not a root
        p[r] = p[s];        // Reduce the path length by one
        r = s;              // Move towards the root
        s = p[s];
    }
    return s;
}
