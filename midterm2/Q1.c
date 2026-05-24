// Q1 EE3410 Algorithms midterm exam 2
// u111061220, 林進成
// 2025/05/05

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the node in adjacency list.
typedef struct adjNode {
    int vertex;           // Vertex number.
    struct adjNode *next; // Pointer to the next node.
} adjNode;

// Define the adjacency list.
typedef struct adjList {
    adjNode *head;        // Pointer to the head of the list.
} adjList;
  
int N, M;                 // Number of people and communications.
adjList *G;               // Adjacency list of the graph.
int *p;                   // Array for recording the preceding vertex.
int *visited;             // Array for reconding the state of vertices.
                          // 0, unvisited; 1, visiting; 2, visited.
adjNode *OrderOfDFS;      // Array for storing the order of processing DFS.

// Read in the graph and initialize variables.
void readGraph(void);      

void isConnected(adjList *graph); 

// Initialization and recursive DFS function call.
void DFS_Call(adjList *graph);                    

// Depth first search starting from vertex v of graph G.
void DFS_d(adjList *graph, int v); 

void printResult(void);

int CollapsingFind(int i); 

int main(void)
{
    readGraph();
    isConnected(G);
    printResult();
    return 0;
}

void readGraph(void)
{   
    int i;                                     // Loop index.
    int u, v;                                  // Vertices of the edge.

    scanf("%d %d", &N, &M);                    // Read vertex and edge count.

    // Allocate space for adjacency list
    G = (adjList*)malloc(N * sizeof(adjList)); 

    for (i = 0; i < N; i++) G[i].head = NULL;  // Initialize adjacency list.

    // Allocate space for predecessor array.
    p = (int*)malloc(N * sizeof(int));         
    
    // Allocate space for visited array.
    visited = (int*)malloc(N * sizeof(int)); 

    OrderOfDFS = NULL;

    // Initialize the array OrderOfDFS.
    for (i = 0; i < N; i++) {
        // Allocate space for the new node.
        adjNode *newNode;
        newNode = (adjNode*)malloc(sizeof(adjNode)); 

        // Set the vertex of the new node.
        newNode->vertex = i;         

        // Insert the new node at the head of the list.
        newNode->next = OrderOfDFS;      
        
        // Update the head of the list.
        OrderOfDFS = newNode; 
    }
    
    for (i = 0; i < M; i++) {
        scanf("%d -> %d", &u, &v);

        // Allocate space for the new node.
        adjNode *newNode;
        newNode = (adjNode*)malloc(sizeof(adjNode)); 

        // Set the vertex of the new node.
        newNode->vertex = v - 1;         

        // Insert the new node at the head of the list.
        newNode->next = G[u - 1].head;      
        
        // Update the head of the list.
        G[u - 1].head = newNode; 
    }
}

void isConnected(adjList *graph)
{
    DFS_Call(graph); // DFS in random order
    DFS_Call(graph); // DFS in decreasing order of finished time.
}

void DFS_Call(adjList *graph)
{
    int v;

    // Initialize to not visited and no predecessor.
    for (v = 0; v < N; v++) {
        visited[v] = 0;
        p[v] = -1; // Set to -1 for the convenience of using CollapsingFind().
    }

    // Perform DFS in the order of OrderOfDFS.
    adjNode *current;
    current = OrderOfDFS;
    OrderOfDFS = NULL;

    // To handle forest case.
    while (current != NULL) {
        if (visited[current->vertex] == 0) {
            DFS_d(graph, current->vertex);
        }
        current = current->next;
    }
}

void DFS_d(adjList *graph, int v) 
{
    adjNode *current; // Pointer to the current node.
    adjNode *newNode; // Pointer to the new node.

    // Start DFS from vertex v.
    visited[v] = 1;
    current = graph[v].head;

    // Traverse the adjacency list of vertex v.
    while (current != NULL) {

        // If the vertex is not visited, process it.
        if (visited[current->vertex] == 0) {
            p[current->vertex] = CollapsingFind(v);;
            DFS_d(graph, current->vertex);
        }
        current = current->next;
    }
    // Push the vertex v into the OrderOfDFS list
    // the stack property automatically ensures the order.
    newNode = (adjNode*)malloc(sizeof(adjNode)); 

    // Set the vertex of the new node
    newNode->vertex = v;         

    // Insert the new node at the head of the list
    newNode->next = OrderOfDFS;      
    
    // Update the head of the list
    OrderOfDFS = newNode; 
}

void printResult()
{
    int i;

    int Connected = -1;

    printf("|V| = %d, |E| = %d, ", N, M);

    for (i = 0; i < N; i++) {
        if (p[i] == -1) Connected += 1;
    }   

    if (Connected > 0) printf("Not connected\n");
    else printf("Connected\n");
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
