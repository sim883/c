#include <stdio.h>
#include <limits.h>

#define MAX_VERTICES 6
#define INF INT_MAX

void dijkstra(int graph[MAX_VERTICES][MAX_VERTICES], int startVertex) {
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES];
    int i, count, v, u, minDist;

    for (i = 0; i < MAX_VERTICES; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[startVertex] = 0;

    for (count = 0; count < MAX_VERTICES - 1; count++) {
        minDist = INF;
        u = -1;

        for (v = 0; v < MAX_VERTICES; v++) {
            if (visited[v] == 0 && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = 1;

        for (v = 0; v < MAX_VERTICES; v++) {
            if (visited[v] == 0 && graph[u][v] != 0 && dist[u] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("시작 정점 %c로부터의 최단 거리:\n", 'A' + startVertex);
    for (i = 0; i < MAX_VERTICES; i++) {
        if (dist[i] == INF) {
            printf("정점 %c: 도달 불가\n", 'A' + i);
        } else {
            printf("정점 %c: %d\n", 'A' + i, dist[i]);
        }
    }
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

    dijkstra(graph, 0);

    return 0;
}
