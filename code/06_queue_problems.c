#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* 题 1：用两个栈实现队列。 */
typedef struct {
    int input[128];
    int output[128];
    size_t input_size;
    size_t output_size;
} TwoStackQueue;

bool two_stack_enqueue(TwoStackQueue *queue, int value)
{
    if (queue->input_size + queue->output_size == 128) {
        return false;
    }
    queue->input[queue->input_size++] = value;
    return true;
}

bool two_stack_dequeue(TwoStackQueue *queue, int *out)
{
    if (queue->output_size == 0) {
        /*
         * input 的栈顶是最新元素。全部倒入 output 后顺序反转，
         * output 的栈顶就变成最早入队的元素。
         */
        while (queue->input_size > 0) {
            queue->output[queue->output_size++] = queue->input[--queue->input_size];
        }
    }
    if (queue->output_size == 0) {
        return false;
    }
    int value = queue->output[--queue->output_size];
    if (out != NULL) {
        *out = value;
    }
    return true;
}

/* 题 2：网格最短路，0 可走、1 障碍，只允许上下左右。 */
typedef struct {
    int row;
    int column;
    int distance;
} Cell;

int shortest_grid_path(const int *grid, int rows, int columns)
{
    /* 起点或终点不可走时，不存在路径。 */
    if (rows <= 0 || columns <= 0 || grid[0] != 0
        || grid[(rows - 1) * columns + columns - 1] != 0) {
        return -1;
    }

    size_t total = (size_t)rows * (size_t)columns;
    bool *visited = calloc(total, sizeof *visited);
    Cell *queue = malloc(total * sizeof *queue);
    if (visited == NULL || queue == NULL) {
        free(visited);
        free(queue);
        return -1;
    }

    size_t front = 0;
    size_t rear = 0;
    queue[rear++] = (Cell){0, 0, 0};
    /*
     * 入队时立即标记，而不是出队时标记。
     * 否则同一格可能被多个相邻格重复加入队列。
     */
    visited[0] = true;
    const int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    while (front < rear) {
        /* 数组队列只递增 front；每个格子最多入队一次。 */
        Cell current = queue[front++];
        if (current.row == rows - 1 && current.column == columns - 1) {
            free(visited);
            free(queue);
            return current.distance;
        }
        for (size_t i = 0; i < 4; ++i) {
            int row = current.row + directions[i][0];
            int column = current.column + directions[i][1];
            if (row < 0 || row >= rows || column < 0 || column >= columns) {
                continue;
            }
            size_t index = (size_t)row * (size_t)columns + (size_t)column;
            if (grid[index] == 0 && !visited[index]) {
                visited[index] = true;
                /* BFS 按距离逐层扩展，新格距离必为当前距离 + 1。 */
                queue[rear++] = (Cell){row, column, current.distance + 1};
            }
        }
    }

    free(visited);
    free(queue);
    return -1;
}

/* 题 3：滑动窗口最大值，双端队列中保存候选下标。 */
void sliding_window_maximum(const int values[], size_t length, size_t window,
                            int output[])
{
    /*
     * deque 保存数组下标而不是值，因为既要比较值，也要判断
     * 下标是否已经离开窗口。有效区间是 [front, rear)。
     */
    size_t *deque = malloc(length * sizeof *deque);
    if (deque == NULL || window == 0 || window > length) {
        free(deque);
        return;
    }

    size_t front = 0;
    size_t rear = 0;
    for (size_t i = 0; i < length; ++i) {
        /* 队首下标若在窗口左边界之外，就已经过期。 */
        while (front < rear && deque[front] + window <= i) {
            ++front;
        }
        /*
         * 队尾值不大于当前值时，永远不可能再成为后续窗口最大值：
         * 当前值更大且离窗口右端更近，因此删除这些无效候选。
         */
        while (front < rear && values[deque[rear - 1]] <= values[i]) {
            --rear;
        }
        deque[rear++] = i;
        if (i + 1 >= window) {
            /* 队列按值单调递减，所以队首就是窗口最大值。 */
            output[i + 1 - window] = values[deque[front]];
        }
    }
    free(deque);
}

int main(void)
{
    TwoStackQueue queue = {{0}, {0}, 0, 0};
    two_stack_enqueue(&queue, 10);
    two_stack_enqueue(&queue, 20);
    int value;
    two_stack_dequeue(&queue, &value);
    printf("双栈队列出队：%d\n", value);

    int grid[3][4] = {{0, 0, 1, 0}, {1, 0, 0, 0}, {0, 0, 1, 0}};
    printf("网格最短路：%d\n", shortest_grid_path(&grid[0][0], 3, 4));

    int values[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int maximums[6];
    sliding_window_maximum(values, 8, 3, maximums);
    for (size_t i = 0; i < 6; ++i) {
        printf("%d%c", maximums[i], i == 5 ? '\n' : ' ');
    }
    return EXIT_SUCCESS;
}
