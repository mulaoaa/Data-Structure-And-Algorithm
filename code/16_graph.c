#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { VERTICES = 6 };
typedef struct { bool edge[VERTICES][VERTICES]; } Graph;

void graph_add_undirected(Graph *graph, size_t a, size_t b)
{
    if (a < VERTICES && b < VERTICES) {
        graph->edge[a][b] = graph->edge[b][a] = true;
    }
}

static void dfs_visit(const Graph *graph, size_t vertex, bool visited[])
{
    visited[vertex] = true; /* 先标记，避免沿环返回后无限递归。 */
    printf("%zu ", vertex);
    for (size_t next = 0; next < VERTICES; ++next)
        if (graph->edge[vertex][next] && !visited[next])
            dfs_visit(graph, next, visited);
}

void graph_dfs(const Graph *graph, size_t start)
{
    bool visited[VERTICES] = {false};
    if (start < VERTICES) dfs_visit(graph, start, visited);
    putchar('\n');
}

void graph_bfs(const Graph *graph, size_t start)
{
    bool visited[VERTICES] = {false};
    size_t queue[VERTICES], front = 0, rear = 0;
    if (start >= VERTICES) return;
    visited[start] = true; /* 入队即标记，防止重复入队。 */
    queue[rear++] = start;
    while (front < rear) {
        size_t vertex = queue[front++];
        printf("%zu ", vertex);
        for (size_t next = 0; next < VERTICES; ++next) {
            if (graph->edge[vertex][next] && !visited[next]) {
                visited[next] = true;
                queue[rear++] = next;
            }
        }
    }
    putchar('\n');
}

int main(void)
{
    Graph graph = {{{false}}};
    graph_add_undirected(&graph, 0, 1);
    graph_add_undirected(&graph, 0, 2);
    graph_add_undirected(&graph, 1, 3);
    graph_add_undirected(&graph, 2, 4);
    graph_add_undirected(&graph, 4, 5);
    graph_dfs(&graph, 0);
    graph_bfs(&graph, 0);
    return 0;
}
