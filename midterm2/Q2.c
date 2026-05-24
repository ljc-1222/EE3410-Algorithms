// Q2 EE3410 Algorithms midterm exam 2
// u111061220, 林進成
// 2025/05/05

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
	int v;
	struct node* next;
} node;

int V, E;
node** G;
int D;
int *d, *visited;

void readGraph(void);
void findD(void);
void printResult(void);

int main(void)
{
    readGraph();
	findD();
	printResult();
	return 0;
}

void readGraph(void)
{
	int i, u, v;

	scanf("%d %d", &V, &E);

	G = (node**)malloc(V * sizeof(node*));

	for (i = 0; i < V; i++) {
		G[i] = NULL;
	}

	for (i = 0; i < E; i++) {
		scanf("%d %d", &u, &v);
		u--; v--;

		node* new1 = (node*)malloc(sizeof(node));
		new1->v = v;
		new1->next = G[u];
		G[u] = new1;

		node* new2 = (node*)malloc(sizeof(node));
		new2->v = u;
		new2->next = G[v];
		G[v] = new2;
	}
}

void findD(void) // Dijkstra's algorithm.
{
	int i, j, min_d, u, v, max;

    d = (int*)malloc(V * sizeof(int));
	visited = (int*)malloc(V * sizeof(int));

    D = -1;

	for (i = 0; i < V; i++) {
		for (j = 0; j < V; j++) {
			d[j] = V * V;
			visited[j] = 0;
		}
		d[i] = 0;

		for (j = 0; j < V; j++) {
			min_d = V * V;
			u = -1;
			for (v = 0; v < V; v++) {
				if (!visited[v] && d[v] < min_d) {
					min_d = d[v];
					u = v;
				}
			}
			if (u == -1) break;
			visited[u] = 1;

			node* current = G[u];
			while (current != NULL) {
				if (d[u] + 1 < d[current->v]) {
					d[current->v] = d[u] + 1;
				}
				current = current->next;
			}
		}
		max = 0;
		for (j = 0; j < V; j++) {
			if (d[j] > max) max = d[j];
		}

		if (max > D) D = max;
	}
}

void printResult()
{
    printf("|V| = %d, |E| = %d, ", V, E);
    printf("D = %d\n", D);
}
