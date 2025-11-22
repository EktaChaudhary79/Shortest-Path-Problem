#include <stdio.h>
#include <limits.h>
#include <time.h>

#define MAX 50
#define INF 999999

// ----- Function for finding the vertex with minimum distance -----
int findMin(int dist[], int visited[], int n) {
    int i, min = INF, index = -1;
    for (i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

// ----- Dijkstra’s Algorithm -----
void dijkstra(int graph[MAX][MAX], int n, int src) {
    int dist[MAX], visited[MAX];
    int i, j;

    for (i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (i = 0; i < n - 1; i++) {
        int u = findMin(dist, visited, n);
        visited[u] = 1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && graph[u][j] != 0 &&
                dist[u] + graph[u][j] < dist[j]) 
            {
                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    printf("\nDijkstra Shortest Distances:\n");
    for (i = 0; i < n; i++) {
        printf("From %d to %d : %d\n", src, i, dist[i]);
    }
}

// ----- Bellman–Ford Algorithm -----
void bellmanFord(int graph[MAX][MAX], int n, int src) {
    int dist[MAX];
    int i, u, v;

    for (i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[src] = 0;

    // Relax all edges (n - 1) times
    for (i = 1; i <= n - 1; i++) {
        for (u = 0; u < n; u++) {
            for (v = 0; v < n; v++) {
                if (graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }
    }

    // Check for negative cycle
    for (u = 0; u < n; u++) {
        for (v = 0; v < n; v++) {
            if (graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                printf("\nNegative cycle detected!\n");
                return;
            }
        }
    }

    printf("\nBellman–Ford Shortest Distances:\n");
    for (i = 0; i < n; i++) {
        printf("From %d to %d : %d\n", src, i, dist[i]);
    }
}

int main() {
    int graph[MAX][MAX];
    int n, src;
    int i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 for no edge):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    // ---------------- Dijkstra Execution Time ----------------
    clock_t start1 = clock();
    dijkstra(graph, n, src);
    clock_t end1 = clock();
    double time1 = (double)(end1 - start1) / CLOCKS_PER_SEC;

    // ---------------- Bellman–Ford Execution Time ----------------
    clock_t start2 = clock();
    bellmanFord(graph, n, src);
    clock_t end2 = clock();
    double time2 = (double)(end2 - start2) / CLOCKS_PER_SEC;

    // ---------------- Comparison ----------------
    printf("\nExecution Time Comparison:\n");
    printf("Dijkstra      : %f seconds\n", time1);
    printf("Bellman–Ford  : %f seconds\n", time2);

    return 0;
}
