#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { N = 5, INF = INT_MAX / 4 };

/* 邻接矩阵 Dijkstra：只适用于非负边权。 */
void dijkstra(const int graph[N][N], size_t source, int distance[N])
{
    bool settled[N] = {false};
    for (size_t i = 0; i < N; ++i) distance[i] = INF;
    distance[source] = 0;
    for (size_t round = 0; round < N; ++round) {
        size_t vertex = N;
        for (size_t i = 0; i < N; ++i)
            if (!settled[i] && (vertex == N || distance[i] < distance[vertex]))
                vertex = i;
        if (vertex == N || distance[vertex] == INF) break;
        settled[vertex] = true;
        for (size_t next = 0; next < N; ++next) {
            if (graph[vertex][next] >= INF) continue;
            int candidate = distance[vertex] + graph[vertex][next];
            if (candidate < distance[next]) distance[next] = candidate;
        }
    }
}

/* Prim：每次把离当前生成树最近的顶点加入。 */
int prim_mst(const int graph[N][N])
{
    int cheapest[N];
    bool included[N] = {false};
    for (size_t i = 0; i < N; ++i) cheapest[i] = INF;
    cheapest[0] = 0;
    int total = 0;
    for (size_t round = 0; round < N; ++round) {
        size_t vertex = N;
        for (size_t i = 0; i < N; ++i)
            if (!included[i] && (vertex == N || cheapest[i] < cheapest[vertex]))
                vertex = i;
        if (vertex == N || cheapest[vertex] == INF) return -1;
        included[vertex] = true;
        total += cheapest[vertex];
        for (size_t next = 0; next < N; ++next)
            if (!included[next] && graph[vertex][next] < cheapest[next])
                cheapest[next] = graph[vertex][next];
    }
    return total;
}

int main(void)
{
    int graph[N][N] = {
        {0, 4, 1, INF, INF}, {4, 0, 2, 1, INF}, {1, 2, 0, 5, 8},
        {INF, 1, 5, 0, 3}, {INF, INF, 8, 3, 0}
    };
    int distance[N];
    dijkstra(graph, 0, distance);
    for (size_t i = 0; i < N; ++i) printf("%d%c", distance[i], i+1==N?'\n':' ');
    printf("最小生成树权重：%d\n", prim_mst(graph));
    return 0;
}
