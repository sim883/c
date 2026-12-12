#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 6
#define MAX_EDGES 20

typedef struct Edge {
    int src;
    int dest;
    int weight;
} Edge;

typedef struct Graph {
    int numVertices;
    int numEdges;
    Edge edges[MAX_EDGES];
} Graph;

int parent[MAX_VERTICES];

Graph* createGraph(int vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = vertices;
    graph->numEdges = 0;
    return graph;
}

void addEdge(Graph* graph, int src, int dest, int weight) {
    graph->edges[graph->numEdges].src = src;
    graph->edges[graph->numEdges].dest = dest;
    graph->edges[graph->numEdges].weight = weight;
    graph->numEdges++;
}

int findParent(int i) {
    while (parent[i] != i) {
        i = parent[i];
    }
    return i;
}

void unionVertices(int a, int b) {
    int rootA = findParent(a);
    int rootB = findParent(b);
    parent[rootB] = rootA;
}

int compareEdges(const void* a, const void* b) {
    Edge* edgeA = (Edge*)a;
    Edge* edgeB = (Edge*)b;
    return edgeA->weight - edgeB->weight;
}

void kruskalMST(Graph* graph) {
    int i;
    int edgeCount = 0;
    int idx = 0;
    int totalWeight = 0;

    for (i = 0; i < graph->numVertices; i++) {
        parent[i] = i;
    }

    qsort(graph->edges, graph->numEdges, sizeof(Edge), compareEdges);

    printf("크루스칼 MST 선택 간선:\n");
    while (edgeCount < graph->numVertices - 1 && idx < graph->numEdges) {
        Edge nextEdge = graph->edges[idx++];
        int rootSrc = findParent(nextEdge.src);
        int rootDest = findParent(nextEdge.dest);

        if (rootSrc != rootDest) {
            printf("%c - %c (가중치: %d)\n", 'A' + nextEdge.src, 'A' + nextEdge.dest, nextEdge.weight);
            totalWeight += nextEdge.weight;
            unionVertices(rootSrc, rootDest);
            edgeCount++;
        }
    }
    printf("최소 신장 트리 총 가중치: %d\n", totalWeight);
}

int main(void) {
    Graph* graph = createGraph(MAX_VERTICES);

    addEdge(graph, 0, 1, 4);
    addEdge(graph, 0, 2, 2);
    addEdge(graph, 1, 2, 5);
    addEdge(graph, 1, 3, 10);
    addEdge(graph, 2, 4, 3);
    addEdge(graph, 4, 3, 4);
    addEdge(graph, 3, 5, 11);
    addEdge(graph, 4, 5, 8);

    kruskalMST(graph);

    free(graph);
    return 0;
}
