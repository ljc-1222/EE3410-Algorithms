// Q2 EE3410 Algorithms midterm exam 1
// u111061220, 林進成
// 2025/04/07

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct adjNode {
    int vertex;           // Vertex number
    struct adjNode *next; // Pointer to the next node
} adjNode;

typedef struct adjList {
    adjNode *head;        // Pointer to the head of the list
} adjList;

int NS;
int V, E;             // Number of vertices and edges
adjList *G;           // Adjacency list of the graph
int *p;               // Array to store the parent of each node
int *R;               // Array to store the root of each node
int *NV;              

void readGraph(void); // Read the graph from standard input  
void Connect(void);
void WeightedUnion(int i, int j);
int CollapsingFind(int i); 
int FindMaxVertices(int *r);

int main(void)
{
    readGraph();               // Read the graph from stdin
    Connect();
    printf("Disjoint Sets: %d\n", NS);
    printf("largest num of V is: %d\n", FindMaxVertices(R));

}

void readGraph(void)
{   
    int i;                                     // Loop index
    int u, v;                                  // Vertices of the edge

    scanf("%d %d", &V, &E);                    // Read vertex and edge count

    printf("|V| = %d, |E| = %d\n", V, E);      // Print vertex and edge count

    // Allocate space for adjacency list
    G = (adjList*)malloc(V * sizeof(adjList)); 

    for (i = 0; i < V; i++) G[i].head = NULL;  // Initialize adjacency list

    // Allocate space for parent array
    p = (int*)malloc(V * sizeof(int));

    // Allocate space for root array
    R = (int*)malloc(V * sizeof(int));         

    for (i = 0; i < E; i++) {                  // Read each edge (u, v)
        scanf("%d %d", &u, &v);                // Read the edge
        // Allocate space for the new node
        adjNode *newNode;
        newNode = (adjNode*)malloc(sizeof(adjNode)); 

        // Set the vertex of the new node
        newNode->vertex = v - 1;         

        // Insert the new node at the head of the list
        newNode->next = G[u - 1].head;      
        
        // Update the head of the list
        G[u - 1].head = newNode;               
    }                                  
}

void Connect(void)
{
    int i;                             // Loop index
    int root0, root1;                  // Roots of the sets containing u and v
    adjNode *current;                  // Pointer to the current node
    NS = V;                            // Reset the number of disjoint sets

    for (i = 0; i < V; i++) p[i] = -1; // Initialize parent array

    for (i = 0; i < V; i++) {
        current = G[i].head;           // Get the head of the list

        while (current != NULL) {
            // Find the root of the sets containing u and v
            root0 = CollapsingFind(i);
            root1 = CollapsingFind(current->vertex);

            // If u and v are in different sets, union them
            if (root0 != root1) {
                NS--;
                WeightedUnion(root0, root1);
            }

            // Move to the next node
            current = current->next;
        }
    }

    // Find the root of each vertex
    for (i = 0; i < V; i++) {
        R[i] = CollapsingFind(i);
    }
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

int FindMaxVertices(int *r)
{
    int VMax;
    int i;

    VMax = 0;

    NV = (int*)malloc(V * sizeof(int));

    for (i = 0; i < V; i++) NV[i] = 0;

    for (i = 0; i < V; i++) {
        NV[R[i]]++;
        if (NV[R[i]] > VMax) VMax = NV[R[i]];
    }

    return VMax;
}
