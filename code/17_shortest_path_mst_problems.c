#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { size_t from, to; int weight; } Edge;

/* 题 1：Bellman-Ford，支持负边并检测可达负环。 */
bool bellman_ford(size_t n, const Edge edges[], size_t edge_count,
                  size_t source, int distance[])
{
    const int inf = INT_MAX / 4;
    for (size_t i = 0; i < n; ++i) distance[i] = inf;
    distance[source] = 0;
    for (size_t round = 1; round < n; ++round) {
        bool changed = false;
        for (size_t i = 0; i < edge_count; ++i) {
            Edge e = edges[i];
            int64_t candidate = (int64_t)distance[e.from] + e.weight;
            if (distance[e.from] != inf && candidate > -inf
                && candidate < distance[e.to]) {
                distance[e.to] = (int)candidate;
                changed = true;
            }
        }
        if (!changed) break;
    }
    for (size_t i = 0; i < edge_count; ++i) {
        Edge e = edges[i];
        int64_t candidate = (int64_t)distance[e.from] + e.weight;
        if (distance[e.from] != inf && candidate < distance[e.to]) {
            return false;
        }
    }
    return true;
}

/* 并查集供 Kruskal 使用。 */
static size_t find_root(size_t parent[], size_t x)
{
    if (parent[x] != x) parent[x] = find_root(parent, parent[x]);
    return parent[x];
}

static int compare_edge(const void *a, const void *b)
{
    int x = ((const Edge *)a)->weight, y = ((const Edge *)b)->weight;
    return (x > y) - (x < y);
}

/* 题 2：Kruskal 最小连接成本；不连通时返回 -1。 */
int kruskal_mst(size_t n, Edge edges[], size_t edge_count)
{
    size_t parent[64], rank[64] = {0};
    if (n == 0 || n > 64) return -1;
    for (size_t i = 0; i < n; ++i) parent[i] = i;
    qsort(edges, edge_count, sizeof edges[0], compare_edge);
    size_t selected = 0;
    int total = 0;
    for (size_t i = 0; i < edge_count && selected + 1 < n; ++i) {
        size_t a = find_root(parent, edges[i].from);
        size_t b = find_root(parent, edges[i].to);
        if (a == b) continue; /* 加入此边会形成环。 */
        if (rank[a] < rank[b]) { size_t t = a; a = b; b = t; }
        parent[b] = a;
        if (rank[a] == rank[b]) ++rank[a];
        total += edges[i].weight;
        ++selected;
    }
    return selected + 1 == n ? total : -1;
}

/* 题 3：至多使用 k 条边的最短路（限制版 Bellman-Ford）。 */
int shortest_with_edge_limit(size_t n, const Edge edges[], size_t edge_count,
                             size_t source, size_t target, size_t k)
{
    const int inf = INT_MAX / 4;
    int distance[64], previous[64];
    if (n > 64) return -1;
    for (size_t i = 0; i < n; ++i) distance[i] = inf;
    distance[source] = 0;
    for (size_t round = 0; round < k; ++round) {
        /* 必须读取上一轮快照，防止一轮内偷偷使用多条边。 */
        for (size_t i = 0; i < n; ++i) previous[i] = distance[i];
        for (size_t i = 0; i < edge_count; ++i) {
            Edge e = edges[i];
            int64_t candidate = (int64_t)previous[e.from] + e.weight;
            if (previous[e.from] != inf && candidate > -inf
                && candidate < distance[e.to]) {
                distance[e.to] = (int)candidate;
            }
        }
    }
    return distance[target] == inf ? -1 : distance[target];
}

int main(void)
{
    Edge directed[] = {{0,1,4},{0,2,5},{1,2,-2},{2,3,3}};
    int distance[4];
    printf("无负环：%s\n", bellman_ford(4, directed, 4, 0, distance) ? "是":"否");
    Edge undirected[] = {{0,1,1},{1,2,2},{0,2,4},{2,3,1},{1,3,5}};
    printf("Kruskal 权重：%d\n", kruskal_mst(4, undirected, 5));
    printf("至多 2 条边到 3：%d\n",
           shortest_with_edge_limit(4, directed, 4, 0, 3, 2));
    return 0;
}
