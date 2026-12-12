#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 6

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph {
    int numVertices;
    Node* adjLists[MAX_VERTICES];
    int visited[MAX_VERTICES];
} Graph;

Node* createNode(int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

Graph* createGraph(int vertices) {
    int i;
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = vertices;

    for (i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
        graph->visited[i] = 0;
    }
    return graph;
}

void addDirectedEdge(Graph* graph, int src, int dest) {
    Node* temp;
    Node* newNode = createNode(dest);
    if (graph->adjLists[src] == NULL) {
        graph->adjLists[src] = newNode;
    } else {
        temp = graph->adjLists[src];
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void addEdge(Graph* graph, int src, int dest) {
    addDirectedEdge(graph, src, dest);
    addDirectedEdge(graph, dest, src);
}

void resetVisited(Graph* graph) {
    int i;
    for (i = 0; i < graph->numVertices; i++) {
        graph->visited[i] = 0;
    }
}

void printAdjList(Graph* graph) {
    int i;
    printf("G9의 인접 리스트\n");
    for (i = 0; i < graph->numVertices; i++) {
        Node* temp;
        printf("정점 %c의 인접 리스트", 'A' + i);
        temp = graph->adjLists[i];
        while (temp != NULL) {
            printf(" -> %c", 'A' + temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

void bfs(Graph* graph, int startVertex) {
    int queue[MAX_VERTICES];
    int front = 0;
    int rear = 0;

    graph->visited[startVertex] = 1;
    queue[rear++] = startVertex;

    while (front < rear) {
        int currentVertex = queue[front++];
        Node* temp = graph->adjLists[currentVertex];
        printf("%c ", 'A' + currentVertex);

        while (temp != NULL) {
            int adjVertex = temp->vertex;
            if (graph->visited[adjVertex] == 0) {
                graph->visited[adjVertex] = 1;
                queue[rear++] = adjVertex;
            }
            temp = temp->next;
        }
    }
}

void freeGraph(Graph* graph) {
    int i;
    for (i = 0; i < graph->numVertices; i++) {
        Node* temp = graph->adjLists[i];
        while (temp != NULL) {
            Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(graph);
}

int main(void) {
    Graph* graph = createGraph(MAX_VERTICES);

    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 4);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 5);

    printAdjList(graph);

    resetVisited(graph);
    printf("\nBFS 탐색 순서 (시작 정점 A): ");
    bfs(graph, 0);
    printf("\n");

    freeGraph(graph);
    return 0;
}
