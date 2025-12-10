#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct graphNode* graphPointer;
typedef struct graphNode {
	int vertex;
	graphPointer link;
};



graphPointer attach(graphPointer* node_of_graph, int vertex) {
	graphPointer temp = (graphPointer)malloc(sizeof(*temp));
	if (temp == NULL) {
		fprintf(stderr, "malloc failed\n");
		exit(1);
	}

	temp->vertex = vertex;
	temp->link = NULL;

	if (*node_of_graph == NULL) {
		*node_of_graph = temp;
		return temp;
	}

	graphPointer last = *node_of_graph;
	while (last->link != NULL) {
		last = last->link;
	}

	last->link = temp;

	return temp;
}

int visited[MAX] = { 0 };

void dfs(int v, graphPointer graph[]) {
	graphPointer w;
	visited[v] = 1;
	printf("%d ", v);

	for (w = graph[v]; w; w = w->link) {

		if (visited[w->vertex] == 0) {
			dfs(w->vertex, graph);
		}
	}
}


int main() {
	FILE* fp;
	fopen_s(&fp, "in.txt", "r");

	int n;
	int result = fscanf_s(fp, "%d", &n);
	if (result == 0) {
		exit(0);
	}

	graphPointer graph[MAX] = { NULL };

	int temp;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			fscanf_s(fp, "%d", &temp);
			if (temp) {
				attach(&graph[i], j);
			}
		}
	}


	graphPointer graph_back[MAX];

	for (int i = 1; i <= n; i++) {
		graph_back[i] = graph[i];
	}

	for (int i = 1; i <= n; i++) {
		printf("Vertex %d: ", i);
		while (graph_back[i]) {
			printf("%d ", graph_back[i]->vertex);
			graph_back[i] = graph_back[i]->link;
		}
		printf("\n");
	}

	int input = 0;
	while (1) {
		printf("scanf_s ют╥б: ");
		scanf_s("%d", &input);
		if (input == -1) {
			break;
		}
		for (int i = 1; i <= n; i++) {
			visited[i] = 0;
			graph_back[i] = graph[i];
		}
		dfs(input, graph_back);
		printf("\n");
	}


	return 0;
}