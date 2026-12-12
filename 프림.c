#include <stdio.h>
#include <limits.h>

#define MAX_VERTICES 6
#define INF INT_MAX

void primMST(int graph[MAX_VERTICES][MAX_VERTICES], int startVertex) {
    int parent[MAX_VERTICES];
    int key[MAX_VERTICES];
    int visited[MAX_VERTICES];
    int i, count, v, u, minKey;
    int totalWeight = 0;

    for (i = 0; i < MAX_VERTICES; i++) {
        key[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    key[startVertex] = 0;

    for (count = 0; count < MAX_VERTICES - 1; count++) {
        minKey = INF;
        u = -1;

        for (v = 0; v < MAX_VERTICES; v++) {
            if (visited[v] == 0 && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = 1;

        for (v = 0; v < MAX_VERTICES; v++) {
            if (graph[u][v] != 0 && visited[v] == 0 && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    printf("프림 MST 선택 간선 (시작 정점 %c):\n", 'A' + startVertex);
    for (i = 0; i < MAX_VERTICES; i++) {
        if (parent[i] != -1) {
            printf("%c - %c (가중치: %d)\n", 'A' + parent[i], 'A' + i, graph[i][parent[i]]);
            totalWeight += graph[i][parent[i]];
        }
    }
    printf("최소 신장 트리 총 가중치: %d\n", totalWeight);
}

int main(void) {
    int graph[MAX_VERTICES][MAX_VERTICES] = {
        {0, 4, 2, 0, 0, 0},
        {4, 0, 5, 10, 0, 0},
        {2, 5, 0, 0, 3, 0},
        {0, 10, 0, 0, 4, 11},
        {0, 0, 3, 4, 0, 8},
        {0, 0, 0, 11, 8, 0}
    };

    primMST(graph, 0);

    return 0;
}
