#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* 题 1：跳跃游戏。farthest 表示当前可达前缀能扩展到的最远位置。 */
bool can_jump(const int steps[], size_t n)
{
    size_t farthest = 0;
    for (size_t i = 0; i < n && i <= farthest; ++i) {
        if (steps[i] < 0) {
            return false; /* 题目模型只允许非负最大跳跃距离。 */
        }
        size_t reach = i + (size_t)steps[i];
        if (reach > farthest) {
            farthest = reach;
        }
        if (farthest + 1 >= n) {
            return true;
        }
    }
    return n == 0;
}

typedef struct { int start, end; } Interval;
static int by_end(const void *a, const void *b)
{
    int x=((const Interval*)a)->end, y=((const Interval*)b)->end;
    return (x>y)-(x<y);
}

/* 题 2：活动选择。总选结束最早的兼容活动，为未来留最大空间。 */
size_t maximum_activities(Interval a[], size_t n)
{
    qsort(a, n, sizeof a[0], by_end);
    size_t selected = 0;
    int last_end = 0;
    for (size_t i = 0; i < n; ++i)
        if (selected == 0 || a[i].start >= last_end) {
            ++selected;
            last_end = a[i].end;
        }
    return selected;
}

static int by_start(const void *a, const void *b)
{
    int x = ((const Interval *)a)->start;
    int y = ((const Interval *)b)->start;
    return (x > y) - (x < y);
}

/* 题 3：用最少区间覆盖 [0,target]。每步选当前可接续且延伸最远者。 */
size_t minimum_cover(Interval a[], size_t n, int target)
{
    size_t used = 0;
    size_t i = 0;
    int covered = 0;
    /* 按起点排序；起点相同的顺序不影响本轮取最大终点。 */
    qsort(a, n, sizeof a[0], by_start);
    while (covered < target) {
        int farthest = covered;
        while (i < n && a[i].start <= covered) {
            if (a[i].end > farthest) {
                farthest = a[i].end;
            }
            ++i;
        }
        if (farthest == covered) {
            return 0;
        }
        covered = farthest;
        ++used;
    }
    return used;
}

int main(void)
{
    int s[]={2,3,1,1,4}; printf("可到达：%s\n",can_jump(s,5)?"是":"否");
    Interval a[]={{1,3},{2,5},{4,7},{6,9},{8,10}};
    printf("活动数：%zu\n",maximum_activities(a,5));
    Interval b[]={{0,2},{1,5},{4,7},{6,10}};
    printf("覆盖数：%zu\n",minimum_cover(b,4,10));
    return 0;
}
