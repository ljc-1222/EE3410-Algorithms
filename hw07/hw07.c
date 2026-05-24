// EE3410 HW07 Grouping Friends
// 111061220, 林進成
// 2025/04/21

#include <stdio.h>        // Standard I/O.
#include <stdlib.h>       // Standard library.
#include <string.h>       // string functions
#include <sys/time.h>     // For gettimeofday().

#define NAME_LEN 16       // Four UTF-8 Chinese chars plus '\0'.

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
int SubGroup;             // Number of subgroups.
adjList *G;               // Adjacency list of the graph.
int *p;                   // Array for recording the preceding vertex.

int *visited;             // Array for recording the state of vertices.
                          // 0, unvisited; 1, visiting; 2, visited.

char **NameToID;          // Pair each name to an ID (0 ~ N - 1).
adjNode *OrderOfDFS;      // Array for storing the order of processing DFS.

// Read in the graph and initialize variables.
void readGraph(void);

// Find the ID corresponding to the name.
int FindID(char *name);

// To get Gᵀ from G.
adjList* GraphTranspose(adjList *graph);

// Get the current time in seconds.
double GetTime(void);

// To find strongly connected components from G.
void SCC(adjList *graph);

// Initialization and recursive DFS function call.
void DFS_Call(adjList *graph);

// Depth first search starting from vertex v of graph G.
void DFS_d(adjList *graph, int v);

// Print out the subgroups.
void PrintSubgroups(void);

// Find the set containing vertex i with collapsing rule.
int CollapsingFind(int i);

int main(void)
{
    double t;

    readGraph();

    t = GetTime();

    SCC(G);

    t = GetTime() - t;

    printf("N = %d M = %d ", N, M);
    printf("Subgroup = %d CPU time = %f\n", SubGroup, t);
    printf("Number of subgroups: %d\n", SubGroup);
    PrintSubgroups();

    return 0;
}

void readGraph(void)
{
    int i;                                     // Loop index.
    char *n1, *n2;                             // Names in each edge.
    int u, v;                                  // Vertices of the edge.
    adjNode *newNode;                          // New adjacency-list node.

    scanf("%d %d", &N, &M);                    // Read vertex and edge count.

    // Allocate space for adjacency list
    G = (adjList*)malloc(N * sizeof(adjList));

    for (i = 0; i < N; i++) G[i].head = NULL;  // Initialize adjacency list.

    // Allocate space for predecessor array.
    p = (int*)malloc(N * sizeof(int));

    // Allocate space for visited array.
    visited = (int*)malloc(N * sizeof(int));

    // Allocate space for NameToID array.
    NameToID = (char**)malloc(N * sizeof(char*));

    // Initialize OrderOfDFS array
    OrderOfDFS = NULL;

    // Give each name an ID.
    for (i = 0; i < N; i++) {
        NameToID[i] = (char *)malloc(NAME_LEN * sizeof(char));
        scanf("%15s", NameToID[i]);
    }

    // Allocate space for n1 and n2.
    n1 = (char *)malloc(NAME_LEN * sizeof(char));
    n2 = (char *)malloc(NAME_LEN * sizeof(char));

    for (i = 0; i < M; i++) {
        scanf("%15s -> %15s", n1, n2);
        u = FindID(n1);
        v = FindID(n2);

        // Allocate space for the new node.
        newNode = (adjNode*)malloc(sizeof(adjNode));

        // Set the vertex of the new node.
        newNode->vertex = v;

        // Insert the new node at the head of the list.
        newNode->next = G[u].head;

        // Update the head of the list.
        G[u].head = newNode;
    }

    // Initialize the array OrderOfDFS.
    for (i = 0; i < N; i++) {
        // Allocate space for the new node.
        newNode = (adjNode*)malloc(sizeof(adjNode));

        // Set the vertex of the new node.
        newNode->vertex = i;

        // Insert the new node at the head of the list.
        newNode->next = OrderOfDFS;

        // Update the head of the list.
        OrderOfDFS = newNode;
    }
}

int FindID(char *name)
{
    int ID;    // ID of the name.

    // Search the ID of the name.
    for (ID = 0; ID < N; ID++) {
        // If found, return that ID value.
        if (strcmp(NameToID[ID], name) == 0) return ID;
    }

    return -1; // If not found, return -1.
}

adjList *GraphTranspose(adjList *graph)
{
    int v;            // Loop index.
    adjNode *current; // Pointer to the current node.
    adjNode *newNode; // Pointer to the new node.
    adjList *graph_T; // Transpose graph.

    // Allocate space for the transpose graph
    graph_T = (adjList*)malloc(N * sizeof(adjList));
    for (v = 0; v < N; v++) graph_T[v].head = NULL;

    // For every vertex v in the graph.
    for (v = 0; v < N; v++) {
        current = graph[v].head;

        // Traverse the adjacency list of vertex v.
        while (current != NULL) {
            // Allocate space for the new node.
            newNode = (adjNode*)malloc(sizeof(adjNode));

            // Set the vertex of the new node.
            newNode->vertex = v;

            // Insert the new node at the head of the list
            newNode->next = graph_T[current->vertex].head;

            // Update the head of the list
            graph_T[current->vertex].head = newNode;

            // Move to the next vertex.
            current = current->next;
        }
    }

    return graph_T;
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds
}

void SCC(adjList *graph)
{
    // Create the transpose version of G.
    adjList *graph_T;
    // Allocate space for the transpose graph
    graph_T = GraphTranspose(graph);

    // Perform DFS to get array f[1:n].
    DFS_Call(graph);

    // Perform DFS on Gᵀ.
    DFS_Call(graph_T);
}

void DFS_Call(adjList *graph)
{
    int v;
    adjNode *current;

    SubGroup = N;

    // Initialize to not visited and no predecessor.
    for (v = 0; v < N; v++) {
        visited[v] = 0;
        p[v] = -1; // Set to -1 for the convenience of using CollapsingFind().
    }

    // Perform DFS in the order of OrderOfDFS.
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
            SubGroup = SubGroup - 1;
            p[current->vertex] = v;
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

void PrintSubgroups(void)
{
    int i, j;
    int root;

    for (i = 0; i < N; i++) {
        p[i] = CollapsingFind(i); // Find the root of the set
    }

    for (i = 0; i < SubGroup; i++) {
        root = -1;

        printf("  SubGroup %d:", i + 1);

        for (j = 0; j < N; j++) {
            if (root == -1) {
                if (p[j] == -1) root = j;
                else if (p[j] < N) root = p[j];
            }

            if (p[j] == root || (p[j] == -1 && j == root)) {
                printf(" %s", NameToID[j]);
                p[j] = N;
            }
        }
        printf("\n");
    }
}

int CollapsingFind(int i)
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
