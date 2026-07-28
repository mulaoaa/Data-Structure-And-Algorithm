#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* 题 1：DFS 统计由 1 组成的四方向岛屿。 */
static void flood(char *grid, size_t rows, size_t columns, size_t r, size_t c)
{
    if (r >= rows || c >= columns || grid[r * columns + c] != '1') return;
    grid[r * columns + c] = '0'; /* 原地标记访问。 */
    if (r > 0) flood(grid, rows, columns, r - 1, c);
    if (c > 0) flood(grid, rows, columns, r, c - 1);
    flood(grid, rows, columns, r + 1, c);
    flood(grid, rows, columns, r, c + 1);
}

size_t count_islands(char *grid, size_t rows, size_t columns)
{
    size_t count = 0;
    for (size_t r = 0; r < rows; ++r)
        for (size_t c = 0; c < columns; ++c)
            if (grid[r * columns + c] == '1') {
                ++count;
                flood(grid, rows, columns, r, c);
            }
    return count;
}

/* 题 2：BFS 二染色判断无向图是否为二分图。 */
bool is_bipartite(const bool *edges, size_t n)
{
    int color[32] = {0};
    size_t queue[32];
    if (n > 32) return false;
    for (size_t start = 0; start < n; ++start) {
        if (color[start] != 0) continue;
        size_t front = 0, rear = 0;
        color[start] = 1;
        queue[rear++] = start;
        while (front < rear) {
            size_t vertex = queue[front++];
            for (size_t next = 0; next < n; ++next) {
                if (!edges[vertex * n + next]) continue;
                if (color[next] == 0) {
                    color[next] = -color[vertex];
                    queue[rear++] = next;
                } else if (color[next] == color[vertex]) return false;
            }
        }
    }
    return true;
}

/* 题 3：Kahn 算法拓扑排序，同时检测有向环。 */
bool topological_sort(const bool *edges, size_t n, size_t output[])
{
    size_t indegree[32] = {0}, queue[32], front = 0, rear = 0, written = 0;
    if (n > 32) return false;
    for (size_t from = 0; from < n; ++from)
        for (size_t to = 0; to < n; ++to)
            if (edges[from * n + to]) ++indegree[to];
    for (size_t i = 0; i < n; ++i)
        if (indegree[i] == 0) queue[rear++] = i;
    while (front < rear) {
        size_t from = queue[front++];
        output[written++] = from;
        for (size_t to = 0; to < n; ++to)
            if (edges[from * n + to] && --indegree[to] == 0)
                queue[rear++] = to;
    }
    return written == n; /* 少于 n 表示剩余顶点位于有向环中。 */
}

int main(void)
{
    char grid[3][4] = {{'1','1','0','0'}, {'0','1','0','1'}, {'1','0','0','1'}};
    printf("岛屿：%zu\n", count_islands(&grid[0][0], 3, 4));
    bool undirected[3][3] = {{false,true,true},{true,false,true},{true,true,false}};
    printf("二分图：%s\n", is_bipartite(&undirected[0][0], 3) ? "是" : "否");
    bool directed[4][4] = {{false,true,true,false},{false,false,false,true},
                           {false,false,false,true},{false,false,false,false}};
    size_t order[4];
    printf("可拓扑排序：%s\n",
           topological_sort(&directed[0][0], 4, order) ? "是" : "否");
    return 0;
}
