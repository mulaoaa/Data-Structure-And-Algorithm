#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
} Node;

/* 题 1：用开区间约束验证 BST，避免只比较父子节点。 */
static bool validate(const Node *root, long long lower, long long upper)
{
    if (root == NULL) return true;
    if (root->key <= lower || root->key >= upper) return false;
    return validate(root->left, lower, root->key)
        && validate(root->right, root->key, upper);
}

bool is_valid_bst(const Node *root)
{
    return validate(root, LLONG_MIN, LLONG_MAX);
}

/* 题 2：BST 中序遍历有序，找到第 k 小（k 从 1 开始）。 */
static bool kth_visit(const Node *root, size_t *remaining, int *answer)
{
    if (root == NULL) return false;
    if (kth_visit(root->left, remaining, answer)) return true;
    if (--*remaining == 0) {
        *answer = root->key;
        return true;
    }
    return kth_visit(root->right, remaining, answer);
}

bool kth_smallest(const Node *root, size_t k, int *answer)
{
    return k > 0 && answer != NULL && kth_visit(root, &k, answer);
}

/* 题 3：利用键的大小关系寻找 BST 最近公共祖先。 */
const Node *bst_lca(const Node *root, int first, int second)
{
    while (root != NULL) {
        if (first < root->key && second < root->key) root = root->left;
        else if (first > root->key && second > root->key) root = root->right;
        else return root; /* 两键分居两侧，或其中一个等于当前键。 */
    }
    return NULL;
}

int main(void)
{
    Node n2 = {2, NULL, NULL}, n4 = {4, NULL, NULL};
    Node n6 = {6, NULL, NULL}, n8 = {8, NULL, NULL};
    Node n3 = {3, &n2, &n4}, n7 = {7, &n6, &n8};
    Node root = {5, &n3, &n7};
    int answer;
    printf("合法 BST：%s\n", is_valid_bst(&root) ? "是" : "否");
    kth_smallest(&root, 3, &answer);
    printf("第 3 小：%d\n", answer);
    printf("2 与 4 的祖先：%d\n", bst_lca(&root, 2, 4)->key);
    return 0;
}
