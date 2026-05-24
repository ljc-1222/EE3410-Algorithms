// Q2 EE3410 Algorithms final exam
// u111061220, 林進成
// 2025/06/02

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

void readGraph(void);
void DFS_Call(int start);
void DFS_d(int v);

int N, M;               
adjList *G;            
int *visited;          

int main(void) 
{
    int i;

    readGraph();
    
    // Case 1
    DFS_Call(100); // O(|V| + |E|)

    // O(|U|)
    if (visited[99] == 1 && visited[4999] == 1 && visited[9999] == 1) {
        printf("Set 1 is connected\n");
    }
    else printf("Set 1 is not connected\n");

    // Case 2
    DFS_Call(5550); // O(|V| + |E|)

    // O(|U|)
    for (i = 5549; i < 5559; i++) {
        if (visited[i] == 0) {
            i = M;
            printf("Set 2 is not connected\n");
        }
    }
    if (i == 5559) printf("Set 2 is connected\n");

    // Case 3
    DFS_Call(6000); // O(|V| + |E|)

    // O(|U|)
    for (i = 5999; i < 6029; i++) {
        if (visited[i] == 0) {
            i = M;
            printf("Set 3 is not connected\n");
        }
    }
    if (i == 6029) printf("Set 3 is connected\n");

    return 0;
}

void readGraph(void)
{   
    int i;                                     // Loop index.
    int u,v;
    adjNode *temp;

    scanf("%d %d", &N, &M);                    // Read vertex and edge count.

    printf ("V = %d, E = %d\n", N, M);

    // Allocate space for adjacency list
    G = (adjList*)malloc(N * sizeof(adjList)); 

    visited = (int*)malloc(N * sizeof(int));

    for (i = 0; i < N; i++) G[i].head = NULL;  // Initialize adjacency list.         

    // Give each name an ID.
    for (i = 0; i < M; i++) {
        scanf("%d %d", &u, &v);

        temp = (adjNode*)malloc(sizeof(adjNode));
        temp->vertex = v - 1;
        temp->next = G[u - 1].head;
        G[u - 1].head = temp;

        temp = (adjNode*)malloc(sizeof(adjNode));
        temp->vertex = u - 1;
        temp->next = G[v - 1].head;
        G[v - 1].head = temp;
    }
}

void DFS_Call(int start)
{
    int i;
    
    for (i = 0; i < N; i++) {
        visited[i] = 0; 
    }

    DFS_d(start - 1);
}

void DFS_d(int v) 
{
    adjNode *current; // Pointer to the current node.

    // Start DFS from vertex v.
    visited[v] = 1;
    current = G[v].head;

    // Traverse the adjacency list of vertex v.
    while (current != NULL) {

        // If the vertex is not visited, process it.
        if (visited[current->vertex] == 0) {
            DFS_d(current->vertex);
        }
        current = current->next;
    }
}
